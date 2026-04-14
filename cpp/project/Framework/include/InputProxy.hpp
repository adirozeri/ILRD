#ifndef ILRD_RD175_INPUTPROXY_HPP
#define ILRD_RD175_INPUTPROXY_HPP

#include <memory>
#include "IListener.hpp"

namespace ilrd
{

class IKeyArgs
{
public:
    virtual int GetKey() = 0;
    virtual ~IKeyArgs(){}        
};

class IInputProxy
{
public:    
    virtual std::shared_ptr<IKeyArgs> GetKeyArgs(int fd, IListener::Mode mode) = 0;    
    virtual ~IInputProxy(){} 
};

} // namespace ilrd

#endif // ILRD_RD175_INPUTPROXY_HPP