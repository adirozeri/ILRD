#include <iostream>
#include <mutex>
#include <vector>
#include <thread>

static std::mutex g_mutex;
static int g_counter;

template <class T>
class ScopeLock
{
public:
    explicit ScopeLock(T& locker_) : m_locker(locker_)
    {
        m_locker.lock();
    }

    ~ScopeLock() noexcept
    {
        m_locker.unlock();
    }

    ScopeLock(const ScopeLock&) = delete;
    ScopeLock& operator=(const ScopeLock&) = delete;

private:
    T& m_locker;
};

void Worker()
{
    for (int i = 0; i < 2000; i++)
    {
        ScopeLock<std::mutex> lock(g_mutex);
        ScopeLock<std::mutex> lock1(g_mutex);
        ++g_counter;
        
    }   
}

int main()
{
    const int NUM_THREADS = 500;

    for (int j = 0; j < 10; ++j)
    {
        g_counter = 0;

        std::vector<std::thread> threads;
        threads.reserve(NUM_THREADS);

        for (int i = 0; i < NUM_THREADS; ++i)
        {
            threads.emplace_back(Worker);
        }

        for (auto& t : threads)
        {
            t.join();
        }

        std::cout << g_counter << std::endl;
    }

    return 0;
}