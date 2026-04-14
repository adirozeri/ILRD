#ifndef ILRD_RD175_MINIONPROXY_HPP
#define ILRD_RD175_MINIONPROXY_HPP

#include <utility>
#include <string>

#include "IMinionProxy.hpp"
#include "UID.hpp"
#include "UDP.hpp"

namespace ilrd
{
class MinionProxy : public IMinionProxy
{
public:
	// MinionProxy(std::pair<std::string, int> minion_address);
    MinionProxy(const char* minion_ip, uint16_t minion_port/* , uint16_t response_port */);
        
    void Read(size_t offset, size_t length, const UID& uid);
    void Write(size_t offset, size_t length, const char* write_data, const UID& uid);
private:
    UDPClientSocket m_send_socket;
    // UDPServerSocket m_recv_socket;

};

 
} // namespace ilrd

#endif // ILRD_RD175_MINIONPROXY_HPP
