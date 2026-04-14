#ifndef ILRD_RD175_RESPONSEPROXY_HPP
#define ILRD_RD175_RESPONSEPROXY_HPP

#include <unordered_map>
#include <cstdint>
#include <memory>

#include "InputProxy.hpp"
#include "UDP.hpp"
#include "UID.hpp"

namespace ilrd
{

class ResponseProxy : public IInputProxy
{
public:
    ResponseProxy();
    void Init(uint16_t listen_port);
    int GetFd() const;
    std::shared_ptr<IKeyArgs> GetKeyArgs(int fd, IListener::Mode mode);
    void RegisterUID(UID uid, uint64_t nbd_request_id);
    bool Contains(UID uid) const;
    void Remove(UID uid);
    void HandleTimeout(UID uid);


private:
    std::unique_ptr<UDPServerSocket> m_socket;
    std::unordered_map<size_t, uint64_t> m_uid_to_request_id;

    void HandleReadResponse(char* buffer);
    void HandleWriteResponse(char* buffer);


};

} /* namespace ilrd */

#endif /* ILRD_RD175_RESPONSEPROXY_HPP */