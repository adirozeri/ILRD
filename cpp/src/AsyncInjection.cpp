#include "Scheduler.hpp"
#include "AsyncInjection.hpp"

#include "Singleton.hpp"
#include "Logger.hpp"
namespace ilrd
{

AsyncInjection::AsyncInjection(std::function<bool()> action,std::chrono::milliseconds time_interval)
            :m_action(action), m_TimeInterval(time_interval)
{    
    Singleton<Scheduler>::GetInstance()->AddTask(std::make_shared<AsyncInjectionTask>(*this), time_interval);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[AsyncInjection::AsyncInjection] Created AsyncInjection with time interval: " + std::to_string(time_interval.count()) + " milliseconds");
}


void AsyncInjection::PerformAction()
{
    bool stop_polling = m_action();
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[AsyncInjection::PerformAction] Action performed and returned: " + std::to_string(stop_polling));
    if (stop_polling)
    {
        Singleton<Logger>::GetInstance()->Log(Message::INFO, "[AsyncInjection::PerformAction] Action succeeded, deleting instance");
        delete this;
        return;
    }
    
    Singleton<Scheduler>::GetInstance()->AddTask(std::make_shared<AsyncInjectionTask>(*this), m_TimeInterval);
}
AsyncInjection::AsyncInjectionTask::AsyncInjectionTask(AsyncInjection& async_injection)
                :m_async_injection(async_injection)
{}

void AsyncInjection::AsyncInjectionTask::Execute()
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[AsyncInjection::AsyncInjectionTask::Execute] Executing async injection task");
    m_async_injection.PerformAction();
}


// Usage example:
}
