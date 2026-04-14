#ifndef ILRD_RD175_INPUTMEDIATOR_HPP
#define ILRD_RD175_INPUTMEDIATOR_HPP

// #include <functional>
// #include <chrono>
#include <memory>
#include <map>

// #include "LinuxFdListener.hpp"
// #include "Reactor.hpp"
#include "IListener.hpp"
#include "FrameworkTask.hpp"
#include "Singleton.hpp"
#include "ThreadPool.hpp"
#include "InputProxy.hpp"

namespace ilrd
{
class FrameworkTask;

class InputMediator
{
public:
    InputMediator(std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> map);

    void ReactorCallback(int fd, IListener::Mode mode);
private:
    std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> m_map;
};

} // namespace ilrd

#endif // ILRD_RD175_INPUTMEDIATOR_HPP