#ifndef ILRD_RD175_NBDPROXY_HPP
#define ILRD_RD175_NBDPROXY_HPP

#include "InputProxy.hpp"
#include "nbd.hpp"

namespace ilrd
{

class NBDProxy : public IInputProxy
{
public:
    NBDProxy();

    void Init(const char* dev_path, uint64_t size_bytes);

    int GetFd() const;

    std::shared_ptr<IKeyArgs> GetKeyArgs(int fd, IListener::Mode mode);

    void SendReadResponse(uint64_t nbd_request_id,
                          const char* data,
                          size_t length);

    void SendWriteResponse(uint64_t nbd_request_id);

    void SendErrorResponse(uint64_t nbd_request_id, uint32_t error);

private:
    int m_sk;
};

} /* namespace ilrd */

#endif /* ILRD_RD175_NBDPROXY_HPP */