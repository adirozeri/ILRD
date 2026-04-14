#ifndef ILRD_RD175_RAIDMANAGER_HPP
#define ILRD_RD175_RAIDMANAGER_HPP
#include <string>
#include <array>
#include <memory>
#include "Handleton.hpp"

namespace ilrd
{
class MinionProxy;
class RaidManager
{
public:
    void Init(const std::string ips[3], const uint16_t ports[3]);

	void GetMinionAndOffset(size_t offset, std::pair<std::shared_ptr<MinionProxy>, size_t> out_minion_and_offest[2]);
private:
    RaidManager();
    
    friend class Handleton<RaidManager>;
	
	std::array<std::shared_ptr<MinionProxy>, 3> m_MinionProxies;
	static const int MINION_DISK_SPACE = 4 * 1024 * 1024;
	// static const std::array<std::pair<std::string, int>, 3> m_minion_addresses;
    // static const std::array<std::tuple<const char*, uint16_t/* , uint16_t */>, 3> m_minion_config;
    std::array<std::pair<std::string, uint16_t>, 3> m_minion_config;
           
};
 
} // namespace ilrd

#endif // ILRD_RD175_RAIDMANAGER_HPP