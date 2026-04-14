#ifndef ILRD_RD175_ILISTENER_HPP
#define ILRD_RD175_ILISTENER_HPP

#include <vector>
namespace ilrd
{
class IListener
{
public:
    enum Mode 
    { 
        READ = 0, 
        WRITE = 1, 
        NUM_OF_MODES
    };
    using ModeAndFd = std::pair<Mode, int/*fd*/>;

    virtual const std::vector<ModeAndFd>/* & */ Listen(const std::vector<ModeAndFd>& descriptors) = 0;
}; 
} // namespace ilrd

#endif // ILRD_RD175_ILISTENER_HPP


