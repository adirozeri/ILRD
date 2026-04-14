#include <sys/poll.h>  /* epoll_create1, epoll_ctl, epoll_wait */
#include <stdexcept>

#include "LinuxFdListener.hpp"

namespace ilrd
{
LinuxFdListener::LinuxFdListener()
    
{

}

const std::vector<IListener::ModeAndFd> LinuxFdListener::Listen(const std::vector<ModeAndFd>& descriptors)
{
    std::vector<struct pollfd> poll_fds;
    std::vector<IListener::ModeAndFd> ready;
    int num_ready = 0;
    size_t i = 0;

    poll_fds.reserve(descriptors.size());

    for (const auto& mfd : descriptors)
    {
        struct pollfd pfd;
        pfd.fd      = mfd.second;
        pfd.events  = (mfd.first == IListener::READ) ? POLLIN : POLLOUT;
        pfd.revents = 0;
        poll_fds.push_back(pfd);
    }

    num_ready = poll(poll_fds.data(), poll_fds.size(), -1);
    if (-1 == num_ready)
    {
        throw std::runtime_error("poll failed");
    }

    for (i = 0; i < poll_fds.size(); ++i)
    {
        bool is_read  = poll_fds[i].revents & POLLIN;
        bool is_write = poll_fds[i].revents & POLLOUT;

        if ((descriptors[i].first == IListener::READ  && is_read) ||
            (descriptors[i].first == IListener::WRITE && is_write))
        {
            ready.push_back(descriptors[i]);
        }
    }

    return ready;
}
} // namespace ilrd