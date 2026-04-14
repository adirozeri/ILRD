#ifndef ILRD_RD175_ASYNCINJECTION_HPP
#define ILRD_RD175_ASYNCINJECTION_HPP
#include "Scheduler.hpp"

namespace ilrd
{
// this is the manager. purposes:
// 1. Create ISchedulerTask(s)
// 2. Decide if to reschedule
// 3. Execute the action
class AsyncInjection
{
public:
    // Action is a functor returning bool, "true" - done, "false" - reschedule.
    AsyncInjection(std::function<bool()> action,std::chrono::milliseconds time_interval);

private:
                // injectionTask purpose is to
                // 1. be like ISchedulerTask - to have Execute
                // 2. hold the manager (m_async_injection)
                class AsyncInjectionTask : public Scheduler::ISchedulerTask
                {
                public:
                    AsyncInjectionTask(AsyncInjection& async_injection);
                            
                    void Execute();

                private:
                    AsyncInjection& m_async_injection;
                };

    void PerformAction();
 
    ~AsyncInjection(){}
    
    std::function<bool()> m_action;
    std::chrono::milliseconds m_TimeInterval;
};

// Usage example:

}

#endif // ILRD_RD175_ASYNCINJECTION_HPP