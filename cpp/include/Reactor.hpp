#ifndef ILRD_RD175_REACTOR_HPP
#define ILRD_RD175_REACTOR_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include <unordered_map>
#include <vector>
#include <functional>

#include "IListener.hpp"
namespace ilrd
{

struct ModeAndFdHash
{
    size_t operator()(const IListener::ModeAndFd& mfd) const;
};

class Reactor
{
public:
    using ActionFunc = std::function<void(int fd, IListener::Mode mode)>;
    
    Reactor(IListener* listener);

    // Will overwrite if already exists. 
    void AddFd(int fd, IListener::Mode mode, const ActionFunc& proc);
    void RemoveFd(const int fd, const IListener::Mode mode);

    void Run();// Run is blocking, untill all FDs are removed or Stop() was called
    void Stop();// Expected to be called only from a callback function added with AddFd()

private:
    
    IListener* m_fdListener;
    bool m_to_run;
    
    std::unordered_map<IListener::ModeAndFd, ActionFunc, ModeAndFdHash> m_fdToFuncs;
};



} // namespace ilrd

#endif // ILRD_RD175_REACTOR_HPP