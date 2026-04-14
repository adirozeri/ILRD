#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include "Scheduler.hpp"
#include "Logger.hpp"
#include "Singleton.hpp"
namespace ilrd
{
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      Scheduler                                   ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
Scheduler::Scheduler()
{

}
void Scheduler::AddTask(std::shared_ptr<ISchedulerTask> task, std::chrono::milliseconds dt_msec)
{
    task_wrapper_t task_wrapped = std::make_shared<SchedulerTaskWrapper>(task, dt_msec);

    m_arm_mutex.lock();

    m_tasks.Push(task_wrapped);
        
    if (m_tasks.Peek() == task_wrapped)
    {
        m_timer.SetTaskInTimer(task_wrapped->m_execution_time);
    }
    m_arm_mutex.unlock();
}

void Scheduler::OnTimer(sigval sv)
{
    Scheduler* sched = Singleton<Scheduler>::GetInstance();

    task_wrapper_t task_to_execute;
    
    sched->m_arm_mutex.lock();
    
    sched->m_tasks.Pop(task_to_execute);
    
    if (!(sched->m_tasks.IsEmpty()))
    {
        task_wrapper_t task_to_arm = sched->m_tasks.Peek();
        sched->m_timer.SetTaskInTimer(task_to_arm->m_execution_time);
    }
    
    sched->m_arm_mutex.unlock();
    task_to_execute->m_task->Execute();
}


//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      Compare function                            ║
//╚══════════════════════════════════════════════════════════════════════════════════╝

bool Scheduler::Comparator::operator()(task_wrapper_t a, task_wrapper_t b)
{
    if (a->m_execution_time.tv_sec != b->m_execution_time.tv_sec)
    {
        return a->m_execution_time.tv_sec > b->m_execution_time.tv_sec;
    }
    return a->m_execution_time.tv_nsec > b->m_execution_time.tv_nsec;
}

//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      Wrapper                                     ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
Scheduler::SchedulerTaskWrapper::SchedulerTaskWrapper(std::shared_ptr<Scheduler::ISchedulerTask> task, std::chrono::milliseconds dt_msec)
    :       m_task(task)
{
    ::clock_gettime(CLOCK_MONOTONIC, &m_execution_time);
    m_execution_time.tv_sec  += dt_msec.count() / 1000;
    m_execution_time.tv_nsec += (dt_msec.count() % 1000) * 1000000L;
    if (m_execution_time.tv_nsec >= 1000000000L)
    {
        m_execution_time.tv_sec  += 1;
        m_execution_time.tv_nsec -= 1000000000L;
    }
}
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      timer                                       ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
Scheduler::Timer::Timer()
{
    struct sigevent sev;

    ::memset(&sev, 0, sizeof(sev));
    sev.sigev_notify          = SIGEV_THREAD;
    sev.sigev_value.sival_ptr = NULL;
    sev.sigev_notify_function = &Scheduler::OnTimer;

    ::timer_create(CLOCK_MONOTONIC, &sev, &m_timer);
}

void Scheduler::Timer::SetTaskInTimer(struct timespec time_to_run)
{
    struct itimerspec spec;
    Scheduler* sched = Singleton<Scheduler>::GetInstance();

    spec.it_value.tv_sec     = time_to_run.tv_sec;
    spec.it_value.tv_nsec    = time_to_run.tv_nsec;
    spec.it_interval.tv_sec  = 0;
    spec.it_interval.tv_nsec = 0;

    ::timer_settime(sched->m_timer.m_timer, TIMER_ABSTIME, &spec, NULL);

}

} // namespace ilrd