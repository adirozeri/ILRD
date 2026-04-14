#ifndef ILRD_RD175_IMINIONPROXY_HPP
#define ILRD_RD175_IMINIONPROXY_HPP

#include "UID.hpp"

namespace ilrd
{
class IMinionProxy
{
public:
	
    virtual void Read(size_t offset, size_t length, const UID& uid) = 0;
    virtual void Write(size_t offset, size_t length, const char* write, const UID& uid) = 0;
};

} // namespace ilrd

#endif // ILRD_RD175_IMINIONPROXY_HPP