#include <array>
#include <string>
#include <tuple>

#include "RaidManager.hpp"
#include "MinionProxy.hpp"
#include "Singleton.hpp"
#include "Logger.hpp"
#include <string>
namespace ilrd
{

// const std::array<std::tuple<const char*, uint16_t/* , uint16_t */>, 3> RaidManager::m_minion_config =
// {{
//     std::make_tuple("127.0.0.1", 5001),//, 6001),
//     std::make_tuple("127.0.0.1", 5002),//, 6002),
//     std::make_tuple("127.0.0.1", 5003)//, 6003)
// }};

RaidManager::RaidManager()
{
    
}

void RaidManager::Init(const std::string ips[3], const uint16_t ports[3])
{
    for (int i = 0; i < 3; ++i)
    {
        m_minion_config[i] = std::make_pair(ips[i], ports[i]);
    }

    for (size_t i = 0; i < 3; ++i)
    {
        m_MinionProxies[i] = std::make_shared<MinionProxy>(
            m_minion_config[i].first.c_str(),
            m_minion_config[i].second
        );
        Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[RaidManager::Init]:Created MinionProxy for minion " +
            std::to_string(i) + " with IP " + m_minion_config[i].first +
            ", port " + std::to_string(m_minion_config[i].second));


    }
}

void RaidManager::GetMinionAndOffset(size_t offset, std::pair<std::shared_ptr<MinionProxy>, size_t> out_minion_and_offest[2])
{
    size_t minion_index = offset / MINION_DISK_SPACE;

    out_minion_and_offest[0].first = m_MinionProxies[minion_index];
    out_minion_and_offest[0].second = offset % MINION_DISK_SPACE;

    out_minion_and_offest[1].first = m_MinionProxies[minion_index + 1 < m_MinionProxies.size() ? minion_index + 1 : 0];
    out_minion_and_offest[1].second = (4 * 1024 * 1024) + (offset % MINION_DISK_SPACE);
    
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[RaidManager::GetMinionAndOffset]: primary minion offset " + 
        std::to_string(out_minion_and_offest[0].second) +
        ", backup minion offset " + std::to_string(out_minion_and_offest[1].second));
}

} // namespace ilrd