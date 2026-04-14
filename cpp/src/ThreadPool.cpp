#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>
#include <vector>
#include <thread>
#include <functional>
#include <memory>
#include <semaphore>

#include "Logger.hpp"
#include "Singleton.hpp"
#include "ThreadPool.hpp"

namespace ilrd
{
thread_local ThreadPool::threads_state_t ThreadPool::tls_thread_state = ThreadPool::RUNNING;

void ThreadPool::ThreadFunc(ThreadPool* pool)
{
    while (tls_thread_state == ThreadPool::RUNNING)
    {
        ThreadPool::task_ptr_t task;
        // std::cout << "pool->m_tasks: " << (pool->m_tasks.IsEmpty()) << std::endl; 
        (pool->m_tasks).Pop(task/* , std::chrono::milliseconds(5) */);

        if (task)
        {
            // std::cout << "popped someting " << std::endl;

            try
            {
                task->Execute();
            }
            catch(...)
            {
                //std::cout << "exception was thrown and caught" << std::endl;
            }        
        }
    }
    {
        std::lock_guard<std::mutex> lock(pool->m_exited_mutex);
        pool->m_exited.insert(std::this_thread::get_id());
    }
    pool->m_thread_exited_sem.release();

}

//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      ThreadPool                                  ║
//╚══════════════════════════════════════════════════════════════════════════════════╝

ThreadPool::ThreadPool(size_t num_threads)
        :m_resume_sem(0), m_pause_done_sem(0),  m_thread_exited_sem(0)
{
    num_threads = num_threads == 0 ? 1 : num_threads;
    m_threads.reserve(num_threads);
    for (size_t i = 0; i < num_threads; i++)
    {
        m_threads.emplace_back(ThreadFunc, this);
    }
}
ThreadPool::~ThreadPool() noexcept
{
    Kill(m_threads.size());
    Resume();

    for (size_t i = 0; i < m_threads.size(); ++i)
    {
        m_threads[i].join();
    }
}

bool ThreadPool::AddTask(std::shared_ptr<ThreadPool::ITPTask> task)
{
    m_tasks.Push(task);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[ThreadPool::AddTask] Added task with priority " + std::to_string(task->GetPriority()) + " to the thread pool");
    return true;
}

bool ThreadPool::AddTask(std::function<void()> fnc, ThreadPool::priority_t priority)
{
    std::shared_ptr<ThreadPool::ITPTask> task = std::make_shared<ThreadPool::FunctionTask>(fnc, priority);
    ThreadPool::AddTask(task);
    return true;
}
ThreadPool::priority_t ThreadPool::FunctionTask::GetPriority() const
{
    return m_priority;
} 
void ThreadPool::PauseN(size_t n)
{
    for (size_t i = 0; i < n; ++i)
    {
        // std::cout << i << " adding pause task" << std::endl;
        AddTask(std::make_shared<ThreadPool::PauseTask>(*this));
    }
    // std::cout << "PauseN waiting to all paused task will pause" << std::endl;
    for (size_t i = 0; i < n; ++i)
    {
        
        m_pause_done_sem.acquire();
    }
}

void ThreadPool::Pause()
{
    
    PauseN(m_threads.size());

}

void ThreadPool::Resume()
{
    size_t to_release = m_paused_count.load();
    for (size_t i = 0; i < to_release; i++)   
    {
        m_resume_sem.release();
    }
    std::unique_lock<std::mutex> lock(m_resume_mutex);
    m_resume_cv.wait(lock, [this]{ return 0 == m_paused_count.load(); });
}

void ThreadPool::Kill(size_t num_kills)
{
    for (size_t i = 0; i < num_kills; i++)   
    {
        AddTask(std::make_shared<ThreadPool::KillTask>());
    }
    
}
void ThreadPool::SetNumThread(size_t num_threads)
{
    size_t curr_alive = m_threads.size();
    
    if (num_threads > curr_alive)
    {
        size_t to_add = num_threads - curr_alive;
        for (size_t i = 0; i < to_add; ++i)
        {
            m_threads.emplace_back(std::thread(ThreadFunc, this));
        }

        if (m_paused_count > 0)
        {
            ThreadPool::PauseN(to_add);
        }

    }
    else if (num_threads < curr_alive)
    {
        size_t to_kill = curr_alive - num_threads;
        Kill(to_kill);
        for (size_t i = 0; i < to_kill; ++i)
        {
            m_thread_exited_sem.acquire();
        }
        std::vector<std::thread::id> to_erase;
        std::vector<std::thread> to_join;
        {
            std::lock_guard<std::mutex> lock(m_exited_mutex);
            for (auto it = m_threads.begin(); it != m_threads.end(); )
            {
                if (m_exited.count(it->get_id()) > 0)
                {
                    to_erase.push_back(it->get_id());
                    to_join.push_back(std::move(*it));
                    it = m_threads.erase(it);
                }
                else
                {
                    ++it;
                }
            }
            for (auto& id : to_erase)
            {
                m_exited.erase(id);
            }
        }

        for (auto& t : to_join)
        {
            t.join();
        }
    }
    
}

//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      FunctionTask                                ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
ThreadPool::FunctionTask::FunctionTask(std::function<void()> fnc, ThreadPool::priority_t priority)
            :m_func(fnc), m_priority(priority)
{

}

void ThreadPool::FunctionTask::Execute()
{
    m_func();
}
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                                                                  ║
//║                                      text                                   ║
//║                                                                                  ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
size_t ThreadPool::GetNumThreads() const { return m_threads.size(); }
size_t ThreadPool::GetPausedCount() const { return m_paused_count.load(); }



} // namespace ilrd