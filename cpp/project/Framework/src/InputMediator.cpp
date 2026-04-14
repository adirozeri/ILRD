#include "InputMediator.hpp"
#include "Logger.hpp"
#include "Singleton.hpp"
#include "ThreadPool.hpp"

#include <memory>
#include <map>

namespace ilrd
{
class FrameworkTask;

InputMediator::InputMediator(std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> map) 
    : m_map(map)
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[InputMediator::InputMediator] InputMediator created with " + std::to_string(m_map.size()) + " input proxies");
}

void InputMediator::ReactorCallback(int fd, IListener::Mode mode)
{
    
    auto iter = m_map.find(std::pair<IListener::Mode, int>(mode, fd));
    if (iter == m_map.end())
    {
        Singleton<Logger>::GetInstance()->Log(Message::INFO, "[InputMediator::ReactorCallback] No input proxy found for fd: " + std::to_string(fd) + " and mode: " + std::to_string(mode));
        return;
    }
    std::shared_ptr<IInputProxy> input_proxy = iter->second;
    std::shared_ptr<IKeyArgs> key_args = input_proxy->GetKeyArgs(fd, mode);
    if (nullptr == key_args)
    {
        // Singleton<Logger>::GetInstance()->Log(Message::INFO, "[InputMediator::ReactorCallback] GetKeyArgs returned nullptr for fd: " + std::to_string(fd) + ", skipping");
        return;
    }
    Singleton<Logger>::GetInstance()->Log(Message::DEBUG, "[InputMediator::ReactorCallback] Start. called with fd: " + std::to_string(fd) + " and mode: " + std::to_string(mode));
    
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[InputMediator::ReactorCallback] Obtained key args from input proxy for fd: " + std::to_string(fd) + " and mode: " + std::to_string(mode));
    std::shared_ptr<FrameworkTask> tasker = std::make_shared<FrameworkTask>(key_args);
    Singleton<ThreadPool>::GetInstance()->AddTask(std::static_pointer_cast<ThreadPool::ITPTask>(tasker));
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[InputMediator::ReactorCallback] Done. Created FrameworkTask for fd: " + std::to_string(fd) + " and mode: " + std::to_string(mode));
}
} // namespace ilrd
