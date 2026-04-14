#include <iostream>
#include <chrono>
#include <thread>
#include <atomic>
#include <vector>
#include "Scheduler.hpp"
#include "Singleton.hpp"
#include "AsyncInjection.hpp"

using namespace ilrd;

class TimestampTask : public Scheduler::ISchedulerTask
{
public:
    TimestampTask(const std::string& name, std::atomic<bool>& fired)
    :
    m_name(name),
    m_fired(fired)
    {}

    void Execute()
    {
        ::clock_gettime(CLOCK_MONOTONIC, &m_fired_at);
        m_fired.store(true);
        std::cout << m_name << " executed\n";
    }

    struct timespec m_fired_at;

private:
    std::string m_name;
    std::atomic<bool>& m_fired;
};

class TimestampTaskNumName : public Scheduler::ISchedulerTask
{
public:
    TimestampTaskNumName(const size_t name, std::atomic<bool>& fired)
    :
    m_name(name),
    m_fired(fired)
    {}

    void Execute()
    {
        ::clock_gettime(CLOCK_MONOTONIC, &m_fired_at);
        m_fired.store(true);
        std::cout << m_name << " executed\n";
    }

    struct timespec m_fired_at;

private:
    size_t m_name;
    std::atomic<bool>& m_fired;
};

static long DiffMs(const struct timespec& start, const struct timespec& end)
{
    return (end.tv_sec - start.tv_sec) * 1000 +
           (end.tv_nsec - start.tv_nsec) / 1000000L;
}

static void TestSingleTask()
{
    std::cout << "=== TestSingleTask ===\n";

    Scheduler* sched = Singleton<Scheduler>::GetInstance();
    std::atomic<bool> fired(false);

    auto task = std::make_shared<TimestampTask>("TaskA", fired);
    struct timespec before;
    ::clock_gettime(CLOCK_MONOTONIC, &before);

    sched->AddTask(task, std::chrono::milliseconds(300));

    std::this_thread::sleep_for(std::chrono::milliseconds(600));

    if (!fired.load())
    {
        std::cout << "FAIL: task did not fire\n";
        return;
    }

    long diff = DiffMs(before, task->m_fired_at);
    std::cout << "fired after " << diff << "ms (expected ~300ms)\n";

    if (diff >= 250 && diff <= 500)
    {
        std::cout << "PASS\n";
    }
    else
    {
        std::cout << "FAIL: timing off\n";
    }
}

static void TestUrgentTaskPreempts()
{
    std::cout << "=== TestUrgentTaskPreempts ===\n";

    Scheduler* sched = Singleton<Scheduler>::GetInstance();
    std::atomic<bool> fired_slow(false);
    std::atomic<bool> fired_fast(false);

    auto slow_task = std::make_shared<TimestampTask>("SlowTask", fired_slow);
    auto fast_task = std::make_shared<TimestampTask>("FastTask", fired_fast);

    sched->AddTask(slow_task, std::chrono::milliseconds(600));

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    sched->AddTask(fast_task, std::chrono::milliseconds(200));

    std::this_thread::sleep_for(std::chrono::milliseconds(800));

    if (!fired_fast.load() || !fired_slow.load())
    {
        std::cout << "FAIL: not all tasks fired\n";
        return;
    }

    long diff = DiffMs(fast_task->m_fired_at, slow_task->m_fired_at);

    if (diff > 0)
    {
        std::cout << "PASS: fast fired before slow by " << diff << "ms\n";
    }
    else
    {
        std::cout << "FAIL: slow fired before fast\n";
    }
}   

static void TestEmptyScheduler()
{
    std::cout << "=== TestEmptyScheduler ===\n";

    Singleton<Scheduler>::GetInstance();

    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    std::cout << "PASS: no crash on idle scheduler\n";
}

static void StressTest()
{
    size_t count = 500;
    size_t i = 0;

    Scheduler* sched = Singleton<Scheduler>::GetInstance();

    std::vector<std::atomic<bool>> fired_at(count);
    std::fill(fired_at.begin(), fired_at.end(), false);

    std::vector<std::shared_ptr<TimestampTaskNumName>> tasks(count);
    std::generate(tasks.begin(), tasks.end(), [&i,&fired_at]()
                {
                    std::shared_ptr<TimestampTaskNumName> task = std::make_shared<TimestampTaskNumName>(i, fired_at[i]);
                    ++i;
                    return task;
                });
    size_t interval = 100;
    for (size_t k = 0; k < count; k++)
    {
        // std::cout << "adding" << std::endl;
        sched->AddTask(tasks[k], std::chrono::milliseconds(k * interval));
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(count * interval));
    
}
bool SomeTask()
{
    static int counter = 10;
    std::cout << counter << std::endl;
    counter--;
    return (counter == 0);
}
int main()
{
    // TestEmptyScheduler();
    // TestSingleTask();
    // TestUrgentTaskPreempts();
    // StressTest();
    
    new AsyncInjection(SomeTask,std::chrono::milliseconds(1000));
    sleep(555);
    return 0;
}