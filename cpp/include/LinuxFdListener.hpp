#ifndef ILRD_RD175_LINXLISTENER_HPP
#define ILRD_RD175_LINXLISTENER_HPP
#include "IListener.hpp"

namespace ilrd
{
class LinuxFdListener : public IListener
{
public:
    LinuxFdListener();
    virtual const std::vector<ModeAndFd> Listen(const std::vector<ModeAndFd>& descriptors);
};

} // namespace ilrd

#endif // ILRD_RD175_LINXLISTENER_HPP

