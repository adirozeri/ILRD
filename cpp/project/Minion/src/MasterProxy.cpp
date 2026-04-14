
#include <memory>

#include "MasterProxy.hpp"
#include "Handleton.hpp"
#include "Factory.hpp"
#include "AMessageHeader.hpp"
#include "Messages.hpp"
#include "MinionArgs.hpp"
#include "Logger.hpp"
namespace ilrd
{
 
MasterProxy::MasterProxy(uint16_t minion_listen_port, const char* master_ip_address, uint16_t master_response_port)
    : m_recv_socket(minion_listen_port),
      m_send_socket(master_ip_address, master_response_port)
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::MasterProxy] MasterProxy created with listen port " + std::to_string(minion_listen_port) + " and master response port " + std::to_string(master_response_port));
}

int MasterProxy::GetFd() const
{
    return m_recv_socket.GetSocket();
}

std::shared_ptr<IKeyArgs> MasterProxy::GetKeyArgs(int fd, IListener::Mode mode)
{
    if (IListener::WRITE == mode)
    {
        Singleton<Logger>::GetInstance()->Log(Message::WARNING, "[MasterProxy::GetKeyArgs] WRITE mode not supported for MasterProxy with fd: " + std::to_string(fd));
        return nullptr;
    }
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::GetKeyArgs] called with fd: " + std::to_string(fd) + " and mode: " + std::to_string(mode));
    
 
    char full_buf[5120];
    size_t bytes_read = read(fd, full_buf, sizeof(full_buf));
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::GetKeyArgs] read " + std::to_string(bytes_read) + " bytes");

    size_t msg_size = *reinterpret_cast<size_t*>(full_buf);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::GetKeyArgs] size field = " + std::to_string(msg_size));

    MESSAGE_TYPE object_type = *reinterpret_cast<MESSAGE_TYPE*>(full_buf + sizeof(size_t));
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::GetKeyArgs] object_type = " + std::to_string(object_type));

    std::shared_ptr<AMessageHeader> message = Handleton<Factory<AMessageHeader, int>>::GetInstance()->Create(object_type);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::GetKeyArgs] Created message object of type: " + std::to_string(object_type) + " using factory");

    message->FromBuffer(full_buf);

    // delete[] buffer;

    std::shared_ptr<ReadMessage> read_message = std::dynamic_pointer_cast<ReadMessage>(message);

    if (read_message)
    {
        Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::GetKeyArgs] Received ReadMessage with UID " + std::to_string(read_message->GetUID()) + ", offset " + std::to_string(read_message->GetOffset()) + ", length " + std::to_string(read_message->GetLength()));
        return std::make_shared<MinionReadArgs>(
            read_message->GetOffset(),
            read_message->GetLength(),
            UID(read_message->GetUID()));

    }

    std::shared_ptr<WriteMessage> write_message =
        std::dynamic_pointer_cast<WriteMessage>(message);

    if (write_message)
    {
        size_t len = write_message->GetLength();
        std::shared_ptr<std::byte[]> buf(new std::byte[len]);
        memcpy(buf.get(), write_message->GetData(), len);

        return std::make_shared<MinionWriteArgs>(
            write_message->GetOffset(),
            len,
            UID(write_message->GetUID()),
            buf);
}
    return nullptr;
}





void MasterProxy::SendReadResponse(UID uid, char* read_data, size_t length)
{
    std::shared_ptr<AMessageHeader> msg = std::make_shared<ReadResponseMessage>(uid, read_data, length, true);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::SendReadResponse] Created ReadResponseMessage with UID " + std::to_string(uid.GetUID()) + ", length " + std::to_string(length));

    size_t buf_size = msg->GetSize()+sizeof(size_t) /* size prefix */;
    char* buffer = new char[buf_size];

    msg->ToBuffer(buffer);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::SendReadResponse] Serialized ReadResponseMessage with UID " + std::to_string(uid.GetUID()) + ", length " + std::to_string(length) + " to buffer of size " + std::to_string(buf_size) + " bytes");

    m_send_socket.Send(buffer, buf_size);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::SendReadResponse] Sent ReadResponseMessage with UID " + std::to_string(uid.GetUID()) + ", length " + std::to_string(length));

    delete[] buffer;
}

void MasterProxy::SendWriteResponse(UID uid)
{
    std::shared_ptr<AMessageHeader> msg = std::make_shared<WriteResponseMessage>(uid, true);

    size_t buf_size = msg->GetSize()+sizeof(size_t) /* size prefix */;
    char* buffer = new char[buf_size];

    msg->ToBuffer(buffer);

    m_send_socket.Send(buffer, buf_size);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MasterProxy::SendWriteResponse] Sent WriteResponseMessage with UID " + std::to_string(uid.GetUID()));

    delete[] buffer;
}

} // namespace ilrd