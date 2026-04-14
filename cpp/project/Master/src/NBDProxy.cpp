#include <linux/nbd.h>
#include <cstring>
#include <cassert>
#include <stdexcept>

#include "NBDProxy.hpp"
#include "nbd.hpp"
#include "MasterArgs.hpp"

namespace ilrd
{

NBDProxy::NBDProxy()
    : m_sk(-1)
{}

void NBDProxy::Init(const char* dev_path, uint64_t size_bytes)
{
    assert(dev_path);
    m_sk = NBD::Init(dev_path, size_bytes);
    if (-1 == m_sk)
    {
        throw std::runtime_error("NBDProxy::Init failed");
    }
}

int NBDProxy::GetFd() const
{
    assert(-1 != m_sk);
    return m_sk;
}

std::shared_ptr<IKeyArgs> NBDProxy::GetKeyArgs(int /*fd*/, IListener::Mode /*mode*/)
{
    assert(-1 != m_sk);

    NbdRequest req = NBD::ReceiveRequest(m_sk);

    uint64_t request_id = 0;
    memcpy(&request_id, req.handle, sizeof(request_id));

    switch (req.cmd)
    {
    case NBD_CMD_READ:
        return std::make_shared<ReadArgs>(req.offset, req.length, request_id);

    case NBD_CMD_WRITE:
        {
            std::shared_ptr<IKeyArgs> args =
                std::make_shared<WriteArgs>(req.offset,
                                            req.length,
                                            request_id,
                                            req.write_data);
            req.write_data = NULL;
            return args;
        }

    case NBD_CMD_DISC:
        return nullptr;

    default:
        NBD::SendResponse(m_sk, req.handle, 0, NULL, 0);
        return nullptr;
    }
}

void NBDProxy::SendReadResponse(uint64_t nbd_request_id,
                                const char* data,
                                size_t length)
{
    assert(-1 != m_sk);
    char handle[8] = {0};
    memcpy(handle, &nbd_request_id, sizeof(handle));
    NBD::SendResponse(m_sk, handle, 0, data, uint32_t(length));
}

void NBDProxy::SendWriteResponse(uint64_t nbd_request_id)
{
    assert(-1 != m_sk);
    char handle[8] = {0};
    memcpy(handle, &nbd_request_id, sizeof(handle));
    NBD::SendResponse(m_sk, handle, 0, NULL, 0);
}

void NBDProxy::SendErrorResponse(uint64_t nbd_request_id, uint32_t error)
{
    assert(-1 != m_sk);
    char handle[8] = {0};
    memcpy(handle, &nbd_request_id, sizeof(handle));
    NBD::SendResponse(m_sk, handle, error, NULL, 0);
}

} /* namespace ilrd */