#ifndef ILRD_RD175_SCHEDULER_HPP
#define ILRD_RD175_SCHEDULER_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include <functional>
#include <memory>
#include <time.h>
#include <signal.h>
#include <mutex>

#include "Singleton.hpp"
#include "WaitableQueue.hpp"

namespace ilrd
{
class Scheduler
{
public:
    class ISchedulerTask;
    void AddTask(std::shared_ptr<ISchedulerTask> task, std::chrono::milliseconds dt_msec);
    
    class ISchedulerTask
    {
        public:
            virtual ~ISchedulerTask() {};
            virtual void Execute() = 0;
    };

private:
    Scheduler();
    friend class Singleton<Scheduler>;
    
    struct SchedulerTaskWrapper
    {
        SchedulerTaskWrapper(std::shared_ptr<ISchedulerTask> task, std::chrono::milliseconds dt_msec);

        std::shared_ptr<ISchedulerTask> m_task;
        struct timespec m_execution_time;
    };

    class Timer
    {
    public:
        Timer();
        void SetTaskInTimer(struct timespec time_to_run);
    private:
        timer_t m_timer;
    };
    typedef std::shared_ptr<SchedulerTaskWrapper> task_wrapper_t;
    class Comparator
    {
    public:
        bool operator()(task_wrapper_t a, task_wrapper_t b);
    };

    static void OnTimer(sigval sv);
    void SetTaskInTimer(struct timespec abs_time);

    WaitableQueue<task_wrapper_t, PriorityQueue<task_wrapper_t, std::vector<task_wrapper_t>, Comparator>> m_tasks;  
    std::mutex m_arm_mutex;
    Timer m_timer;
    
};

} // namespace ilrd

#endif // ILRD_RD175_SCHEDULER_HPP