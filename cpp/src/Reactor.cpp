#include <algorithm>/* transform */
#include <cstring>

#include "Reactor.hpp"
#include "LinuxFdListener.hpp"

namespace ilrd
{

Reactor::Reactor(IListener* listener)
    :m_fdListener(listener), m_to_run(true)
{

}

void Reactor::AddFd(int fd, IListener::Mode mode, const Reactor::ActionFunc& proc)
{
    m_fdToFuncs[IListener::ModeAndFd(mode, fd)] = proc;
}

void Reactor::RemoveFd(const int fd, const IListener::Mode mode)
{
    m_fdToFuncs.erase(IListener::ModeAndFd(mode, fd));
}

void Reactor::Run()
{
    m_to_run = true;
    while (m_to_run)
    {
        std::vector<IListener::ModeAndFd> keys;
        keys.reserve(m_fdToFuncs.size());
        for (const auto& pair : m_fdToFuncs)
        {
            keys.push_back(pair.first);
        }

        std::vector<IListener::ModeAndFd> fds_modes = m_fdListener->Listen(keys);
        for (auto it = fds_modes.begin(); it != fds_modes.end(); ++it)
        {
            auto func_it = m_fdToFuncs.find(*it);
            if (func_it != m_fdToFuncs.end())
            {
                func_it->second(it->second, it->first);
            }
            if (!m_to_run)
            {
                break;
            }
        }
    }
}

void Reactor::Stop()
{
    m_to_run = false;
}


size_t ModeAndFdHash::operator()(const IListener::ModeAndFd& mfd) const
{
    
    return (mfd.second + mfd.first) * (mfd.second + mfd.first + 1) / 2 + mfd.first;

}

} // namespace ilrd