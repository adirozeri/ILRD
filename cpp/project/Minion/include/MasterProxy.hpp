#ifndef ILRD_RD175_MASTERPROXY_HPP
#define ILRD_RD175_MASTERPROXY_HPP

#include "MinionArgs.hpp"
#include "UDP.hpp"
#include "Handleton.hpp"
namespace ilrd
{
class MasterProxy : public IInputProxy
{
public:
    // explicit MasterProxy(uint16_t listen_port);
    explicit MasterProxy(uint16_t listen_port, const char* master_ip, uint16_t master_response_port);

    int GetFd() const;
    std::shared_ptr<IKeyArgs> GetKeyArgs(int fd, IListener::Mode mode);
    void SendReadResponse(UID uid, char* read_data, size_t length);
    void SendWriteResponse(UID uid);

private:
    friend class Handleton<MasterProxy>;

    UDPServerSocket m_recv_socket;
    UDPClientSocket m_send_socket;

};


} // namespace ilrd

#endif // ILRD_RD175_MASTERPROXY_HPP