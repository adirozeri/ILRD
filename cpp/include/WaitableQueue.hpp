//      ___           ___                        ___                    ___           ___           ___           ___                  
//     /  /\         /  /\           ___        /  /\                  /  /\         /__/\         /  /\         /  /\           ___   
//    /  /::\       /  /::\         /__/\      /  /::\                /  /::\        \  \:\       /  /::\       /  /::\         /__/\  
//   /  /:/\:\     /  /:/\:\        \__\:\    /  /:/\:\              /  /:/\:\        \  \:\     /  /:/\:\     /  /:/\:\        \__\:\ 
//  /  /::\ \:\   /  /:/  \:\       /  /::\  /  /::\ \:\            /  /:/  \:\        \  \:\   /  /::\ \:\   /  /::\ \:\       /  /::\
// /__/:/\:\_\:\ /__/:/ \__\:|   __/  /:/\/ /__/:/\:\_\:\          /__/:/ \__\:\  ______\__\:\ /__/:/\:\ \:\ /__/:/\:\_\:\   __/  /:/\/
// \__\/  \:\/:/ \  \:\ /  /:/  /__/\/:/~~  \__\/~|::\/:/          \  \:\ /  /:/ \  \::::::::/ \  \:\ \:\_\/ \__\/~|::\/:/  /__/\/:/~~ 
//      \__\::/   \  \:\  /:/   \  \::/        |  |:|::/            \  \:\  /:/   \  \:\~~~~~   \  \:\ \:\      |  |:|::/   \  \::/    
//      /  /:/     \  \:\/:/     \  \:\        |  |:|\/              \  \:\/:/     \  \:\        \  \:\_\/      |  |:|\/     \  \:\    
//     /__/:/       \__\::/       \__\/        |__|:|~                \  \::/       \  \:\        \  \:\        |__|:|~       \__\/    
//     \__\/            ~~                      \__\|                  \__\/         \__\/         \__\/         \__\|                 

#ifndef ILRD_RD175_WAITABLEQUEUE_HPP
#define ILRD_RD175_WAITABLEQUEUE_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>
#include <queue>
#include <vector>
#include <mutex>
#include <semaphore>
#include <condition_variable>
namespace ilrd
{
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                                                                  ║
//║                                      WaitableQueue                               ║
//║                                                                                  ║
//╚══════════════════════════════════════════════════════════════════════════════════╝

template<typename T, typename CONTAINER = std::queue<T>>
class WaitableQueue
{
public:
    void Push(T& element);

    void Pop(T& out_param);
    bool Pop(T& out_param,std::chrono::milliseconds time_out_ms);
    bool IsEmpty() const;
    const T& Peek();

private:    
    mutable std::timed_mutex m_mutex;
    mutable std::condition_variable_any m_cond;
    CONTAINER m_q;
};

//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                                                                  ║
//║                                      ProorityQueue                               ║
//║                                                                                  ║
//╚══════════════════════════════════════════════════════════════════════════════════╝

template<typename T, typename PQ_CONTAINER = std::vector<T>, typename COMPARE_FUNC = std::less<T>>
class PriorityQueue : private std::priority_queue<T, PQ_CONTAINER, COMPARE_FUNC> 
{
public:
    void push(T& element);
    void pop();
    const T& front();
    bool empty() const;
    
};

//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                                                                  ║
//║                                      WaitableQueue                               ║
//║                                                                                  ║
//╚══════════════════════════════════════════════════════════════════════════════════╝


template<typename T, typename CONTAINER>
void WaitableQueue<T, CONTAINER>::Push(T& element)
{
    {
    std::unique_lock<std::timed_mutex> lock(m_mutex);
    m_q.push(element);
    }
    m_cond.notify_one();
}
template<typename T, typename CONTAINER>
void WaitableQueue<T, CONTAINER>::Pop(T& out_param)
{
    std::unique_lock<std::timed_mutex> lock(m_mutex);    
    m_cond.wait(lock, 
                [this](){ return !m_q.empty(); }
        );
    out_param = m_q.front();

    m_q.pop();
}

template<typename T, typename CONTAINER>
const T& WaitableQueue<T, CONTAINER>::Peek()
{
    return m_q.front();
}

template<typename T, typename CONTAINER>
bool WaitableQueue<T, CONTAINER>::Pop(T& out_param,std::chrono::milliseconds time_out_ms)
{
    
    auto deadline = std::chrono::steady_clock::now() + time_out_ms;
    std::unique_lock<std::timed_mutex> lock(m_mutex, deadline);
    if (!lock.owns_lock())
    {
        return false;
    }

    if (!m_cond.wait_until(lock, deadline, [this](){ return !m_q.empty(); }))
    {
        return false;
    }

    out_param = m_q.front();
    m_q.pop();

    return true;
}

template<typename T, typename CONTAINER>
bool WaitableQueue<T, CONTAINER>::IsEmpty() const
{
    return m_q.empty();
}

//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                                                                  ║
//║                                      ProorityQueue                               ║
//║                                                                                  ║
//╚══════════════════════════════════════════════════════════════════════════════════╝

template<typename T, typename PQ_CONTAINER, typename COMPARE_FUNC>
void PriorityQueue<T, PQ_CONTAINER, COMPARE_FUNC>::push(T& element)
{
    std::priority_queue<T, PQ_CONTAINER, COMPARE_FUNC>::push(element);
}

template<typename T, typename PQ_CONTAINER, typename COMPARE_FUNC>
void PriorityQueue<T, PQ_CONTAINER, COMPARE_FUNC>::pop()
{
    std::priority_queue<T, PQ_CONTAINER, COMPARE_FUNC>::pop();
}

template<typename T, typename PQ_CONTAINER, typename COMPARE_FUNC>
const T& PriorityQueue<T, PQ_CONTAINER, COMPARE_FUNC>::front()
{
    return std::priority_queue<T, PQ_CONTAINER, COMPARE_FUNC>::top();
}

template<typename T, typename PQ_CONTAINER, typename COMPARE_FUNC>
bool PriorityQueue<T, PQ_CONTAINER, COMPARE_FUNC>::empty() const
{
    return std::priority_queue<T, PQ_CONTAINER, COMPARE_FUNC>::empty();
}


} // namespace ilrd

#endif // ILRD_RD175_WAITABLEQUEUE_HPP