#ifndef ILRD_RD175_THREADPOOL_HPP
#define ILRD_RD175_THREADPOOL_HPP


#include <iostream>

#include <thread> 
#include <functional>
#include <queue>
#include <memory>
#include <semaphore>
#include <set>

#include "WaitableQueue.hpp"
namespace ilrd
{
class ThreadPool;

class ThreadPool
{
public:

    class ITPTask;
    typedef std::shared_ptr<ThreadPool::ITPTask> task_ptr_t;
    // typedef enum TaskPriority
    // {
    //     LOW,
    //     MEDIUM,
    //     HIGH,
    //     SYSTEM
    // } priority_t;

    typedef int priority_t;
    static const priority_t LOW    = 0;
    static const priority_t MEDIUM = 1;
    static const priority_t HIGH   = 2;


    ThreadPool(size_t num_threads = std::thread::hardware_concurrency());
    ~ThreadPool() noexcept;
    void Pause();

    void Resume();
    static void ThreadFunc(ThreadPool* pool);
    void SetNumThread(size_t num_threads);//join, for example use map<id,bool_exited>
    bool AddTask(std::function<void()> fnc, ThreadPool::priority_t priority);
    bool AddTask(std::shared_ptr<ThreadPool::ITPTask> task);


    //╔══════════════════════════════════════════════════════════════════════════════════╗
    //║                                      ITPTask                                     ║
    //╚══════════════════════════════════════════════════════════════════════════════════╝
    class ITPTask
    {
    public:
        virtual void Execute() = 0;
        virtual ~ITPTask() = default;
        virtual priority_t GetPriority() const = 0;
    };
    //╔══════════════════════════════════════════════════════════════════════════════════╗
    //║                                      FunctionTask                                ║
    //╚══════════════════════════════════════════════════════════════════════════════════╝
    class FunctionTask : public ITPTask
    {
    public:
        FunctionTask(std::function<void()> fnc, priority_t priority);
        priority_t GetPriority() const;
        void Execute();

    private:
        std::function<void()> m_func;
        priority_t m_priority;
    };
    //╔══════════════════════════════════════════════════════════════════════════════════╗
    //║                                      FutureTask                                  ║
    //╚══════════════════════════════════════════════════════════════════════════════════╝
    template<typename T>
    class FutureTask : public ITPTask
    {
    public:
        FutureTask(std::function<T()> fnc, priority_t priority);
        priority_t GetPriority() const;
        void Execute();

        T Get();
    private:
        std::function<T()> m_fnc;
        priority_t m_priority;
        T m_ret;
        std::binary_semaphore m_sem;
    };
    template <typename T>
    std::shared_ptr<ThreadPool::FutureTask<T>> AddTask(std::function<T()> fnc, ThreadPool::priority_t priority);
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      testing                                     ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
    size_t GetNumThreads() const;
    size_t GetPausedCount() const;
private:

    void PauseN(size_t n);

    void Kill(size_t num_kills);

    // bool AddTask(std::shared_ptr<ThreadPool::ITPTask> task);

    //╔══════════════════════════════════════════════════════════════════════════════════╗
    //║                                      PauseTask                                   ║
    //╚══════════════════════════════════════════════════════════════════════════════════╝
    class PauseTask : public ITPTask
    {
    public:
        PauseTask(ThreadPool& th): m_th(th) {}

        void Execute()
        {
            // std::cout << "int pause taskkkkkkkkkkkkkkkk " << std::endl;
            ++m_th.m_paused_count;//test
            m_th.m_pause_done_sem.release();
            m_th.m_resume_sem.acquire();
            --m_th.m_paused_count;//test
            m_th.m_resume_cv.notify_one();

        }

        priority_t GetPriority() const
        {
            return ThreadPool::SYSTEM;
        }

        ThreadPool& m_th;
    };
    //╔══════════════════════════════════════════════════════════════════════════════════╗
    //║                                      KillTask                                    ║
    //╚══════════════════════════════════════════════════════════════════════════════════╝
    class KillTask : public ITPTask
    {
    public:
        priority_t GetPriority() const
        {
            return ThreadPool::SYSTEM;
        }

        void Execute()
        {
            tls_thread_state = ThreadPool::DEAD;
        }
    };
    //╔══════════════════════════════════════════════════════════════════════════════════╗
    //║                                      TaskComparator                                  ║
    //╚══════════════════════════════════════════════════════════════════════════════════╝
    class TaskComparator
    {
    public:
        bool operator()(const task_ptr_t& a, const task_ptr_t& b) const
        {
            return a->GetPriority() < b->GetPriority();
        }
    };

    typedef enum ThreadState
    {
        RUNNING,
        PAUSED,
        DEAD
    } threads_state_t;


    static const priority_t SYSTEM = 100;
    WaitableQueue<task_ptr_t ,PriorityQueue<task_ptr_t, std::vector<task_ptr_t>, TaskComparator>> m_tasks;
    std::vector<std::thread> m_threads;
    std::counting_semaphore<99> m_resume_sem;
    std::counting_semaphore<99> m_pause_done_sem;
    std::counting_semaphore<99> m_thread_exited_sem;
    static thread_local threads_state_t tls_thread_state;
    std::set<std::thread::id> m_exited;
    std::mutex m_exited_mutex;
    std::atomic<size_t> m_paused_count;
    std::mutex m_resume_mutex;
    std::condition_variable m_resume_cv;


};
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      FutureTask                                  ║
//╚══════════════════════════════════════════════════════════════════════════════════╝

template <typename T>
std::shared_ptr<ThreadPool::FutureTask<T>> ThreadPool::AddTask(std::function<T()> fnc, ThreadPool::priority_t priority)
{
    std::shared_ptr<ThreadPool::FutureTask<T>> task = std::make_shared<ThreadPool::FutureTask<T>>(fnc, priority);
    ThreadPool::AddTask(task);
    return task;
}

template<typename T>
ThreadPool::FutureTask<T>::FutureTask(std::function<T()> fnc, ThreadPool::priority_t priority)
            : m_fnc(fnc), m_priority(priority), m_sem(0)
{

}
template<typename T>
ThreadPool::priority_t ThreadPool::FutureTask<T>::GetPriority() const
{
    return m_priority;
}

template<typename T>
void ThreadPool::FutureTask<T>::Execute()
{
    try
    {
        m_ret = m_fnc();
    }
    catch (...)
    {
        // m_ret = nullptr;
        m_sem.release();
        return;
    }

    m_sem.release();
}
    

template<typename T>
T ThreadPool::FutureTask<T>::Get()
{
    m_sem.acquire();
    return m_ret;
}   

} // namespace ilrd

#endif // ILRD_RD175_THREADPOOL_HPP59698
