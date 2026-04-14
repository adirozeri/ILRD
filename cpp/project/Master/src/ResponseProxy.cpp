#include <stdexcept>
#include <cstring>
#include <cassert>
#include <cerrno>

#include "ResponseProxy.hpp"
#include "NBDProxy.hpp"
#include "Messages.hpp"
#include "Handleton.hpp"
#include "Logger.hpp"
#include "Singleton.hpp"

namespace ilrd
{

ResponseProxy::ResponseProxy()
    : m_socket(),
      m_uid_to_request_id()
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ResponseProxy::ResponseProxy] created, not yet initialized");
}

void ResponseProxy::Init(uint16_t listen_port)
{
    m_socket.reset(new UDPServerSocket(listen_port));

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ResponseProxy::Init] listening on port " + std::to_string(listen_port));
}

int ResponseProxy::GetFd() const
{
    assert(m_socket != nullptr);
    return m_socket->GetSocket();
}

void ResponseProxy::RegisterUID(UID uid, uint64_t nbd_request_id)
{
    assert(m_socket != nullptr);

    m_uid_to_request_id[uid.GetUID()] = nbd_request_id;

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ResponseProxy::RegisterUID] UID=" + std::to_string(uid.GetUID()) + " nbd_request_id=" + std::to_string(nbd_request_id));
}

std::shared_ptr<IKeyArgs> ResponseProxy::GetKeyArgs(int /*fd*/, IListener::Mode /*mode*/)
{
    assert(m_socket != nullptr);

    char buffer[65536];
    struct sockaddr_in from_addr;

    ssize_t bytes_read = m_socket->Receive(&from_addr, buffer, sizeof(buffer));
    if (bytes_read <= 0)
    {
        Singleton<Logger>::GetInstance()->Log(Message::ERROR, "[ResponseProxy::GetKeyArgs] Receive failed");
        return nullptr;
    }

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ResponseProxy::GetKeyArgs] received " + std::to_string(bytes_read) + " bytes");

    MESSAGE_TYPE msg_type = *reinterpret_cast<MESSAGE_TYPE*>(buffer + sizeof(size_t));

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ResponseProxy::GetKeyArgs] message type=" + std::to_string(msg_type));

    switch (msg_type)
    {
    case READ_RESPONSE:
        HandleReadResponse(buffer);
        break;

    case WRITE_RESPONSE:
        HandleWriteResponse(buffer);
        break;

    default:
        Singleton<Logger>::GetInstance()->Log(Message::ERROR, "[ResponseProxy::GetKeyArgs] unexpected message type=" + std::to_string(msg_type));
        break;
    }

    return nullptr;
}

void ResponseProxy::HandleReadResponse(char* buffer)
{
    ReadResponseMessage msg;
    msg.FromBuffer(buffer);

    UID uid(msg.GetUID());

    std::unordered_map<size_t, uint64_t>::iterator it = m_uid_to_request_id.find(uid.GetUID());

    if (m_uid_to_request_id.end() == it)
    {
        Singleton<Logger>::GetInstance()->Log(Message::ERROR, "[ResponseProxy::HandleReadResponse] UID=" + std::to_string(uid.GetUID()) + " not found in map");
        return;
    }

    uint64_t nbd_request_id = it->second;
    m_uid_to_request_id.erase(it);

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ResponseProxy::HandleReadResponse] UID=" + std::to_string(uid.GetUID()) +
        " nbd_request_id=" + std::to_string(nbd_request_id) + " success=" + std::to_string(msg.IsSuccess()));

    if (msg.IsSuccess())
    {
        Handleton<NBDProxy>::GetInstance()->SendReadResponse(nbd_request_id, msg.GetData(), msg.GetLength());
    }
    else
    {
        Handleton<NBDProxy>::GetInstance()->SendErrorResponse(nbd_request_id, EIO);
    }
}

void ResponseProxy::HandleWriteResponse(char* buffer)
{
    WriteResponseMessage msg;
    msg.FromBuffer(buffer);

    UID uid(msg.GetUID());

    std::unordered_map<size_t, uint64_t>::iterator it = m_uid_to_request_id.find(uid.GetUID());

    if (m_uid_to_request_id.end() == it)
    {
        Singleton<Logger>::GetInstance()->Log(Message::ERROR, "[ResponseProxy::HandleWriteResponse] UID=" + std::to_string(uid.GetUID()) + " not found in map");
        return;
    }

    uint64_t nbd_request_id = it->second;
    m_uid_to_request_id.erase(it);

    Singleton<Logger>::GetInstance()->Log(Message::INFO, 
        "[ResponseProxy::HandleWriteResponse] UID=" +
        std::to_string(uid.GetUID()) +
        " nbd_request_id=" + std::to_string(nbd_request_id) +
        " success=" + std::to_string(msg.IsSuccess()));

    if (msg.IsSuccess())
    {
        Handleton<NBDProxy>::GetInstance()->SendWriteResponse(nbd_request_id);
    }
    else
    {
        Handleton<NBDProxy>::GetInstance()->SendErrorResponse(
            nbd_request_id, EIO);
    }
}

void ResponseProxy::HandleTimeout(UID uid)
{
    auto it = m_uid_to_request_id.find(uid.GetUID());

    if (m_uid_to_request_id.end() == it)
    {
        Singleton<Logger>::GetInstance()->Log(Message::WARNING,
            "[ResponseProxy::HandleTimeout] UID " +
            std::to_string(uid.GetUID()) +
            " not found in request id map, may have already been handled");
        return;
    }

    uint64_t nbd_request_id = it->second;

    Singleton<Logger>::GetInstance()->Log(Message::ERROR,
        "[ResponseProxy::HandleTimeout] timeout for UID " +
        std::to_string(uid.GetUID()) +
        " nbd_request_id " +
        std::to_string(nbd_request_id) +
        ", sending EIO to kernel");

    Handleton<NBDProxy>::GetInstance()->SendErrorResponse(nbd_request_id, EIO);

    m_uid_to_request_id.erase(it);
}

/*
 * Returns true if the UID is still present in the map (not yet handled).
 */
bool ResponseProxy::Contains(UID uid) const
{
    return m_uid_to_request_id.end() != m_uid_to_request_id.find(uid.GetUID());
}

/*
 * Removes a stale entry after timeout, without sending any response.
 */
void ResponseProxy::Remove(UID uid)
{
    m_uid_to_request_id.erase(uid.GetUID());
}
} /* namespace ilrd */