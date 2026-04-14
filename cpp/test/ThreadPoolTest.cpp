#include <cstdlib> /* size_t */
#include <cstring>
#include <cassert> /*  assert  */
#include <iostream>

#include "ThreadPool.hpp"
using namespace ilrd;

typedef std::shared_ptr<ThreadPool::ITPTask> task_ptr_t;


void TestKillDoubleResumeLeak()
{
    const size_t num_threads = 4;
    std::atomic<int> counter(0);

    ilrd::ThreadPool pool(num_threads);

    pool.SetNumThread(0);
    pool.SetNumThread(num_threads);

    pool.Pause();

    pool.AddTask([&counter]()
    {
        ++counter;
    }, ilrd::ThreadPool::HIGH);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    int value_while_paused = counter.load();

    pool.Resume();

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    int value_after_resume = counter.load();

    if (0 != value_while_paused)
    {
        std::cout << "[FAIL] TestKillDoubleResumeLeak: "
                  << "task ran while pool was paused (counter="
                  << value_while_paused << "). "
                  << "Kill() leaked Resume() counts into m_resume_sem.\n";
    }
    else if (1 != value_after_resume)
    {
        std::cout << "[FAIL] TestKillDoubleResumeLeak: "
                  << "task did not run after Resume() "
                  << "(counter=" << value_after_resume << ").\n";
    }
    else
    {
        std::cout << "[PASS] TestKillDoubleResumeLeak\n";
    }
}

void TestSelfIncludeCompilability()
{
    ilrd::ThreadPool pool(2);

    std::atomic<int> counter(0);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    if (2 != counter.load())
    {
        std::cout << "[FAIL] TestSelfIncludeCompilability: "
                  << "pool did not execute tasks correctly "
                  << "(counter=" << counter.load() << ").\n";
    }
    else
    {
        std::cout << "[PASS] TestSelfIncludeCompilability\n";
    }
}


void TestExceptionInTaskSurvival()
{
    std::atomic<int> counter(0);

    ilrd::ThreadPool pool(2);

    pool.AddTask([](){ throw std::runtime_error("task error"); },
                 ilrd::ThreadPool::LOW);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    if (1 != counter.load())
    {
        std::cout << "[FAIL] TestExceptionInTaskSurvival: "
                  << "thread did not recover after throwing task "
                  << "(counter=" << counter.load() << ").\n";
    }
    else
    {
        std::cout << "[PASS] TestExceptionInTaskSurvival\n";
    }
}

void TestFutureTaskResultReachable()
{
    ilrd::ThreadPool pool(2);

    std::function<int()> fnc = []() -> int
    {
        return 21 * 2;
    };

    std::shared_ptr<ilrd::ThreadPool::FutureTask<int>> task =
        pool.AddTask<int>(fnc, ilrd::ThreadPool::LOW);

    int result = task->Get();

    if (42 != result)
    {
        std::cout << "[FAIL] TestFutureTaskResultReachable: "
                  << "expected 42 got " << result << ".\n";
    }
    else
    {
        std::cout << "[PASS] TestFutureTaskResultReachable\n";
    }
}

static const size_t BASE_THREADS = 4;
static const auto SHORT_WAIT = std::chrono::milliseconds(100);
static const auto LONG_WAIT  = std::chrono::milliseconds(100);

static void ReportResult(const char* test_name, bool passed, const char* reason = nullptr)
{
    if (passed)
    {
        std::cout << "\033[42m[PASS]\033[0m " << test_name << "\n";
    }
    else
    {
        std::cout << "\033[41m[FAIL]\033[0m " << test_name;
        if (nullptr != reason)
        {
            std::cout << ": " << reason;
        }
        std::cout << "\n";
    }
}

static size_t CountConcurrentThreads(ilrd::ThreadPool& pool, size_t num_threads)
{
    std::atomic<size_t> peak(0);
    std::atomic<size_t> active(0);
    std::atomic<bool> gate_open(false);

    size_t probe_count = num_threads * 3;

    for (size_t i = 0; i < probe_count; ++i)
    {
        pool.AddTask([&]()
        {
            ++active;

            size_t current = active.load();
            size_t prev = peak.load();
            while (current > prev && !peak.compare_exchange_weak(prev, current))
            {
            }

            while (!gate_open.load())
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            --active;
        }, ilrd::ThreadPool::LOW);
    }

    std::this_thread::sleep_for(LONG_WAIT);
    gate_open.store(true);
    std::this_thread::sleep_for(SHORT_WAIT);

    return peak.load();
}

void TestPauseBlocksAllThreads()
{
    ilrd::ThreadPool pool(BASE_THREADS);
    std::atomic<int> counter(0);
    std::this_thread::sleep_for(SHORT_WAIT);
    
    pool.Pause();
    // std::cout << "After MAIN PAUSE" << std::endl;
    size_t paused_before_tasks = pool.GetPausedCount();

    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);

    std::this_thread::sleep_for(LONG_WAIT);

    int value_while_paused  = counter.load();
    size_t paused_count     = pool.GetPausedCount();

    pool.Resume();
    std::this_thread::sleep_for(SHORT_WAIT);

    int value_after_resume = counter.load();

    if (BASE_THREADS != paused_before_tasks)
    {
        std::cout << "[FAIL] TestPauseBlocksAllThreads: expected "
                  << BASE_THREADS << " paused before tasks, got "
                  << paused_before_tasks << "\n";
        return;
    }
    if (0 != value_while_paused)
    {
        std::cout << "[FAIL] TestPauseBlocksAllThreads: tasks ran while paused (counter="
                  << value_while_paused << ")\n";
        return;
    }
    if (BASE_THREADS != paused_count)
    {
        std::cout << "[FAIL] TestPauseBlocksAllThreads: GetPausedCount wrong during pause: "
                  << paused_count << "\n";
        return;
    }
    if (3 != value_after_resume)
    {
        std::cout << "[FAIL] TestPauseBlocksAllThreads: not all tasks ran after resume (counter="
                  << value_after_resume << ")\n";
        return;
    }

    ReportResult("TestPauseBlocksAllThreads", true);
}

void TestResumeReleasesAllThreads()
{
    ilrd::ThreadPool pool(BASE_THREADS);

    pool.Pause();

    if (BASE_THREADS != pool.GetPausedCount())
    {
        ReportResult("TestResumeReleasesAllThreads", false,
                     "pool did not fully pause before resume");
        return;
    }

    pool.Resume();
    std::this_thread::sleep_for(SHORT_WAIT);

    size_t still_paused = pool.GetPausedCount();
    if (0 != still_paused)
    {
        std::cout << "[FAIL] TestResumeReleasesAllThreads: "
                  << still_paused << " threads still paused after Resume()\n";
        return;
    }

    std::atomic<int> counter(0);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    std::this_thread::sleep_for(SHORT_WAIT);

    if (2 != counter.load())
    {
        std::cout << "[FAIL] TestResumeReleasesAllThreads: tasks did not run after resume (counter="
                  << counter.load() << ")\n";
        return;
    }

    ReportResult("TestResumeReleasesAllThreads", true);
}

void TestMultiplePauseResumeCycles()
{
    ilrd::ThreadPool pool(BASE_THREADS);
    std::atomic<int> counter(0);

    for (int cycle = 0; cycle < 3; ++cycle)
    {
        pool.Pause();

        if (BASE_THREADS != pool.GetPausedCount())
        {
            std::cout << "[FAIL] TestMultiplePauseResumeCycles: cycle " << cycle
                      << " pause count wrong: " << pool.GetPausedCount() << "\n";
            pool.Resume();
            return;
        }

        int before = counter.load();
        pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
        std::this_thread::sleep_for(SHORT_WAIT);

        if (counter.load() != before)
        {
            std::cout << "[FAIL] TestMultiplePauseResumeCycles: task ran during pause on cycle "
                      << cycle << "\n";
            pool.Resume();
            return;
        }

        pool.Resume();
        std::this_thread::sleep_for(SHORT_WAIT);

        if (0 != pool.GetPausedCount())
        {
            std::cout << "[FAIL] TestMultiplePauseResumeCycles: threads still paused after resume on cycle "
                      << cycle << "\n";
            return;
        }
    }

    std::this_thread::sleep_for(SHORT_WAIT);

    if (3 != counter.load())
    {
        std::cout << "[FAIL] TestMultiplePauseResumeCycles: wrong task count at end (counter="
                  << counter.load() << ")\n";
        return;
    }

    ReportResult("TestMultiplePauseResumeCycles", true);
}

void TestSetNumThreadsGrow()
{
    ilrd::ThreadPool pool(BASE_THREADS);

    pool.SetNumThread(BASE_THREADS * 2);
    std::this_thread::sleep_for(SHORT_WAIT);

    size_t reported = pool.GetNumThreads();
    if (BASE_THREADS * 2 != reported)
    {
        std::cout << "[FAIL] TestSetNumThreadsGrow: expected " << BASE_THREADS * 2
                  << " threads, got " << reported << "\n";
        return;
    }

    size_t peak = CountConcurrentThreads(pool, BASE_THREADS * 2);
    if (BASE_THREADS * 2 != peak)
    {
        std::cout << "[FAIL] TestSetNumThreadsGrow: expected peak concurrency " << BASE_THREADS * 2
                  << ", measured " << peak << "\n";
        return;
    }

    ReportResult("TestSetNumThreadsGrow", true);
}

void TestSetNumThreadsShrink()
{
    ilrd::ThreadPool pool(BASE_THREADS * 2);
    std::this_thread::sleep_for(SHORT_WAIT);

    pool.SetNumThread(BASE_THREADS);
    std::this_thread::sleep_for(SHORT_WAIT);

    size_t reported = pool.GetNumThreads();
    if (BASE_THREADS != reported)
    {
        std::cout << "[FAIL] TestSetNumThreadsShrink: expected " << BASE_THREADS
                  << " threads, got " << reported << "\n";
        return;
    }

    size_t peak = CountConcurrentThreads(pool, BASE_THREADS);
    if (BASE_THREADS != peak)
    {
        std::cout << "[FAIL] TestSetNumThreadsShrink: expected peak concurrency " << BASE_THREADS
                  << ", measured " << peak << "\n";
        return;
    }

    ReportResult("TestSetNumThreadsShrink", true);
}

void TestSetNumThreadsShrinkThenGrow()
{
    ilrd::ThreadPool pool(BASE_THREADS);
    std::this_thread::sleep_for(SHORT_WAIT);

    pool.SetNumThread(2);
    std::this_thread::sleep_for(SHORT_WAIT);

    if (2 != pool.GetNumThreads())
    {
        std::cout << "[FAIL] TestSetNumThreadsShrinkThenGrow: shrink failed, got "
                  << pool.GetNumThreads() << "\n";
        return;
    }

    pool.SetNumThread(BASE_THREADS * 2);
    std::this_thread::sleep_for(SHORT_WAIT);

    if (BASE_THREADS * 2 != pool.GetNumThreads())
    {
        std::cout << "[FAIL] TestSetNumThreadsShrinkThenGrow: grow after shrink failed, got "
                  << pool.GetNumThreads() << "\n";
        return;
    }

    size_t peak = CountConcurrentThreads(pool, BASE_THREADS * 2);
    if (BASE_THREADS * 2 != peak)
    {
        std::cout << "[FAIL] TestSetNumThreadsShrinkThenGrow: expected peak concurrency "
                  << BASE_THREADS * 2 << ", measured " << peak << "\n";
        return;
    }

    ReportResult("TestSetNumThreadsShrinkThenGrow", true);
}

void TestSetNumThreadsGrowThenShrink()
{
    ilrd::ThreadPool pool(BASE_THREADS);
    std::this_thread::sleep_for(SHORT_WAIT);

    pool.SetNumThread(BASE_THREADS * 3);
    std::this_thread::sleep_for(SHORT_WAIT);

    if (BASE_THREADS * 3 != pool.GetNumThreads())
    {
        std::cout << "[FAIL] TestSetNumThreadsGrowThenShrink: grow failed, got "
                  << pool.GetNumThreads() << "\n";
        return;
    }

    pool.SetNumThread(BASE_THREADS);
    std::this_thread::sleep_for(SHORT_WAIT);

    if (BASE_THREADS != pool.GetNumThreads())
    {
        std::cout << "[FAIL] TestSetNumThreadsGrowThenShrink: shrink after grow failed, got "
                  << pool.GetNumThreads() << "\n";
        return;
    }

    size_t peak = CountConcurrentThreads(pool, BASE_THREADS);
    if (BASE_THREADS != peak)
    {
        std::cout << "[FAIL] TestSetNumThreadsGrowThenShrink: expected peak concurrency "
                  << BASE_THREADS << ", measured " << peak << "\n";
        return;
    }

    ReportResult("TestSetNumThreadsGrowThenShrink", true);
}

void TestPauseAfterSetNumThreadsGrow()
{
    ilrd::ThreadPool pool(BASE_THREADS);
    pool.SetNumThread(BASE_THREADS * 2);
    std::this_thread::sleep_for(SHORT_WAIT);

    pool.Pause();

    size_t paused = pool.GetPausedCount();
    if (BASE_THREADS * 2 != paused)
    {
        std::cout << "[FAIL] TestPauseAfterSetNumThreadsGrow: expected " << BASE_THREADS * 2
                  << " paused, got " << paused << "\n";
        pool.Resume();
        return;
    }

    std::atomic<int> counter(0);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    std::this_thread::sleep_for(SHORT_WAIT);

    if (0 != counter.load())
    {
        std::cout << "[FAIL] TestPauseAfterSetNumThreadsGrow: task ran while paused after grow\n";
        pool.Resume();
        return;
    }

    pool.Resume();
    std::this_thread::sleep_for(SHORT_WAIT);

    if (1 != counter.load())
    {
        std::cout << "[FAIL] TestPauseAfterSetNumThreadsGrow: task did not run after resume (counter="
                  << counter.load() << ")\n";
        return;
    }

    ReportResult("TestPauseAfterSetNumThreadsGrow", true);
}

void TestPauseAfterSetNumThreadsShrink()
{
    ilrd::ThreadPool pool(BASE_THREADS * 2);
    std::this_thread::sleep_for(SHORT_WAIT);

    pool.SetNumThread(BASE_THREADS);
    std::this_thread::sleep_for(SHORT_WAIT);

    pool.Pause();

    size_t paused = pool.GetPausedCount();
    if (BASE_THREADS != paused)
    {
        std::cout << "[FAIL] TestPauseAfterSetNumThreadsShrink: expected " << BASE_THREADS
                  << " paused after shrink, got " << paused << "\n";
        pool.Resume();
        return;
    }

    std::atomic<int> counter(0);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    std::this_thread::sleep_for(SHORT_WAIT);

    if (0 != counter.load())
    {
        std::cout << "[FAIL] TestPauseAfterSetNumThreadsShrink: task ran while paused after shrink\n";
        pool.Resume();
        return;
    }

    pool.Resume();
    std::this_thread::sleep_for(SHORT_WAIT);

    if (1 != counter.load())
    {
        std::cout << "[FAIL] TestPauseAfterSetNumThreadsShrink: task did not run after resume\n";
        return;
    }

    ReportResult("TestPauseAfterSetNumThreadsShrink", true);
}

void TestGrowWhilePausedNewThreadsNotPaused()
{
    ilrd::ThreadPool pool(BASE_THREADS);

    pool.Pause();

    if (BASE_THREADS != pool.GetPausedCount())
    {
        ReportResult("TestGrowWhilePausedNewThreadsNotPaused", false,
                     "initial pause failed");
        pool.Resume();
        return;
    }

    pool.SetNumThread(BASE_THREADS * 2);
    std::this_thread::sleep_for(SHORT_WAIT);

    std::atomic<int> counter(0);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);

    std::this_thread::sleep_for(LONG_WAIT);

    int value_while_paused = counter.load();

    pool.Resume();
    std::this_thread::sleep_for(SHORT_WAIT);

    int value_after_resume = counter.load();

    if (0 != value_while_paused)
    {
        std::cout << "[FAIL] TestGrowWhilePausedNewThreadsNotPaused: "
                  << value_while_paused << " tasks ran while pool was paused. "
                  << "New threads added during Pause() are not paused.\n";
        return;
    }
    if (3 != value_after_resume)
    {
        std::cout << "[FAIL] TestGrowWhilePausedNewThreadsNotPaused: "
                  << "not all tasks ran after resume (counter=" << value_after_resume << ")\n";
        return;
    }

    ReportResult("TestGrowWhilePausedNewThreadsNotPaused", true);
}

void TestDestructor()
{
    std::atomic<int> counter(0);

    std::cout << "[INFO] TestDestructor: entering destructor, if stuck here dtor deadlocked\n";

    {
        ilrd::ThreadPool pool(BASE_THREADS);

        for (int i = 0; i < 20; ++i)
        {
            pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
        }
    }

    std::cout << "[INFO] TestDestructor: destructor returned\n";

    if (20 != counter.load())
    {
        std::cout << "[FAIL] TestDestructor: "
                  << "not all tasks completed before destruction (counter="
                  << counter.load() << ")\n";
        return;
    }

    ReportResult("TestDestructor", true);
}
void TestFutureTaskGet()
{
    ilrd::ThreadPool pool(BASE_THREADS);

    std::function<int()> fnc = []() -> int
    {
        return 21 * 2;
    };

    std::shared_ptr<ilrd::ThreadPool::FutureTask<int>> task =
        pool.AddTask<int>(fnc, ilrd::ThreadPool::LOW);

    int result = task->Get();

    if (42 != result)
    {
        std::cout << "[FAIL] TestFutureTaskGet: expected 42, got " << result << "\n";
        return;
    }

    ReportResult("TestFutureTaskGet", true);
}

void TestFutureTaskGetBlocksUntilDone()
{
    ilrd::ThreadPool pool(BASE_THREADS);

    std::function<int()> fnc = []() -> int
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        return 99;
    };

    std::shared_ptr<ilrd::ThreadPool::FutureTask<int>> task =
        pool.AddTask<int>(fnc, ilrd::ThreadPool::LOW);

    std::cout << "[INFO] TestFutureTaskGetBlocksUntilDone: calling Get(), if stuck here task never completed\n";

    int result = task->Get();

    if (99 != result)
    {
        std::cout << "[FAIL] TestFutureTaskGetBlocksUntilDone: expected 99, got " << result << "\n";
        return;
    }

    ReportResult("TestFutureTaskGetBlocksUntilDone", true);
}

void TestResumeDoesNotLeakCounts()
{
    ilrd::ThreadPool pool(BASE_THREADS);

    pool.SetNumThread(0);
    pool.SetNumThread(BASE_THREADS);

    /* first pause/resume cycle creates the leak */
    pool.Pause();
    pool.Resume();
    std::this_thread::sleep_for(SHORT_WAIT);

    /* second pause must fully block all threads despite leaked counts */
    pool.Pause();

    std::atomic<int> counter(0);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);

    std::this_thread::sleep_for(LONG_WAIT);

    int value_while_paused = counter.load();
    size_t paused_count    = pool.GetPausedCount();

    pool.Resume();
    std::this_thread::sleep_for(SHORT_WAIT);

    if (BASE_THREADS != paused_count)
    {
        std::cout << "[FAIL] TestResumeDoesNotLeakCounts: "
                  << "only " << paused_count << " of " << BASE_THREADS
                  << " threads actually paused, leaked counts absorbed the rest\n";
        return;
    }
    if (0 != value_while_paused)
    {
        std::cout << "[FAIL] TestResumeDoesNotLeakCounts: "
                  << "tasks ran while paused (counter=" << value_while_paused
                  << "), leaked Resume() counts unblocked threads early\n";
        return;
    }

    ReportResult("TestResumeDoesNotLeakCounts", true);
}

void TestSetNumThreadsShrinkUnderLoad()
{
    ilrd::ThreadPool pool(BASE_THREADS * 2);
    std::atomic<int> counter(0);

    for (int i = 0; i < 100; ++i)
    {
        pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
    }

    pool.SetNumThread(BASE_THREADS);
    pool.SetNumThread(2);
    pool.SetNumThread(BASE_THREADS);

    std::this_thread::sleep_for(LONG_WAIT);

    if (BASE_THREADS != pool.GetNumThreads())
    {
        std::cout << "[FAIL] TestSetNumThreadsShrinkUnderLoad: "
                  << "wrong thread count after repeated shrink (got "
                  << pool.GetNumThreads() << ")\n";
        return;
    }

    ReportResult("TestSetNumThreadsShrinkUnderLoad", true);
}
void TestDtorWhilePaused()
{
    std::atomic<bool> dtor_returned(false);
    std::binary_semaphore done_sem(0);

    std::thread t([&]()
    {
        {
            ilrd::ThreadPool pool(BASE_THREADS);
            pool.Pause();
        }
        dtor_returned.store(true);
        done_sem.release();
    });

    t.detach();

    std::cout << "[INFO] TestDtorWhilePaused: if stuck here, dtor deadlocked on paused pool\n";

    bool completed = done_sem.try_acquire_for(std::chrono::seconds(5));

    if (!completed || !dtor_returned.load())
    {
        std::cout << "[FAIL] TestDtorWhilePaused: destructor deadlocked on paused pool\n";
        return;
    }

    ReportResult("TestDtorWhilePaused", true);
}

void TestTasksNotLostDuringNormalOperation()
{
    ilrd::ThreadPool pool(BASE_THREADS);
    std::atomic<int> counter(0);
    const int task_count = 1000;

    for (int i = 0; i < task_count; ++i)
    {
        pool.AddTask([&counter]()
        {
            std::this_thread::sleep_for(std::chrono::microseconds(100));
            ++counter;
        }, ilrd::ThreadPool::LOW);
    }

    /* shrink while queue is still full, kill tasks race with work tasks */
    pool.SetNumThread(2);

    std::this_thread::sleep_for(LONG_WAIT * 3);

    if (task_count != counter.load())
    {
        std::cout << "[FAIL] TestTasksNotLostDuringNormalOperation: "
                  << "expected " << task_count << " completed, got "
                  << counter.load() << " (tasks lost during shrink)\n";
        return;
    }

    ReportResult("TestTasksNotLostDuringNormalOperation", true);
}

void TestStress()
{
    const size_t NUM_TASKS      = 10000;
    const size_t NUM_CYCLES     = 5;
    const size_t THREAD_SIZES[] = {2, 8, 4, 16, 4};

    std::atomic<int> counter(0);

    std::cout << "[INFO] TestStress: starting " << NUM_CYCLES
              << " cycles of resize + pause/resume under load\n\n";

    ilrd::ThreadPool pool(BASE_THREADS);

    for (size_t cycle = 0; cycle < NUM_CYCLES; ++cycle)
    {
        size_t new_size = THREAD_SIZES[cycle];

        std::cout << "[INFO] cycle " << cycle << " -------- resizing to "
                  << new_size << " threads\n";

        pool.SetNumThread(new_size);

        std::cout << "[INFO] cycle " << cycle << " -------- enqueuing "
                  << NUM_TASKS << " tasks\n";

        for (size_t i = 0; i < NUM_TASKS; ++i)
        {
            pool.AddTask([&counter]()
            {
                ++counter;
            }, ilrd::ThreadPool::LOW);
        }

        std::cout << "[INFO] cycle " << cycle << " -------- tasks enqueued, counter so far="
                  << counter.load() << ", sending Pause to " << new_size << " threads\n";

        pool.Pause();

        std::cout << "[INFO] cycle " << cycle << " -------- Pause() returned, paused_count="
                  << pool.GetPausedCount() << "/" << new_size << "\n";

        if (new_size != pool.GetPausedCount())
        {
            std::cout << "\033[41m[FAIL]\033[0m TestStress: "
                      << "cycle " << cycle
                      << " pause count wrong: expected " << new_size
                      << " got " << pool.GetPausedCount() << "\n";
            pool.Resume();
            return;
        }

        std::cout << "[INFO] cycle " << cycle << " -------- all " << new_size
                  << " threads confirmed paused, enqueuing 2 extra tasks\n";

        int counter_before_extra = counter.load();
        pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);
        pool.AddTask([&counter](){ ++counter; }, ilrd::ThreadPool::LOW);

        std::this_thread::sleep_for(SHORT_WAIT);

        std::cout << "[INFO] cycle " << cycle << " -------- after wait: counter="
                  << counter.load() << " (was " << counter_before_extra
                  << " before extra tasks, delta should be 0)\n";

        if (counter.load() != counter_before_extra)
        {
            std::cout << "\033[41m[FAIL]\033[0m TestStress: "
                      << "cycle " << cycle
                      << " tasks ran while paused, counter jumped from "
                      << counter_before_extra << " to " << counter.load() << "\n";
            pool.Resume();
            return;
        }

        std::cout << "[INFO] cycle " << cycle << " -------- calling Resume()\n";

        pool.Resume();
        std::this_thread::sleep_for(SHORT_WAIT);

        std::cout << "[INFO] cycle " << cycle << " -------- Resume() done, paused_count="
                  << pool.GetPausedCount() << " (should be 0), counter="
                  << counter.load() << "\n";

        if (0 != pool.GetPausedCount())
        {
            std::cout << "\033[41m[FAIL]\033[0m TestStress: "
                      << "cycle " << cycle
                      << " threads still paused after Resume(), paused_count="
                      << pool.GetPausedCount() << "\n";
            return;
        }

        std::cout << "[INFO] cycle " << cycle << " -------- DONE\n\n";
    }

    std::cout << "[INFO] TestStress: all cycles done, waiting for remaining tasks...\n";

    std::this_thread::sleep_for(LONG_WAIT);

    size_t expected = NUM_TASKS * NUM_CYCLES + NUM_CYCLES * 2;

    std::cout << "[INFO] TestStress: expected=" << expected
              << " completed=" << counter.load() << "\n";

    if (expected != static_cast<size_t>(counter.load()))
    {
        std::cout << "\033[41m[FAIL]\033[0m TestStress: "
                  << "expected " << expected
                  << " tasks completed, got " << counter.load() << "\n";
        return;
    }

    ReportResult("TestStress", true);
}

int main()
{
    std::cout << "=== Pause / Resume ===\n";
    TestPauseBlocksAllThreads();
    TestResumeReleasesAllThreads();
    TestMultiplePauseResumeCycles();

    std::cout << "\n=== SetNumThread ===\n";
    TestSetNumThreadsGrow();
    TestSetNumThreadsShrink();
    TestSetNumThreadsShrinkThenGrow();
    TestSetNumThreadsGrowThenShrink();
    TestSetNumThreadsShrinkUnderLoad();

    std::cout << "\n=== SetNumThread + Pause/Resume ===\n";
    TestPauseAfterSetNumThreadsGrow();
    TestPauseAfterSetNumThreadsShrink();
    TestGrowWhilePausedNewThreadsNotPaused();

    std::cout << "=== Destructor ===\n";
    TestDestructor();
    TestDtorWhilePaused();

    std::cout << "=== FutureTask ===\n";
    TestFutureTaskGet();
    TestFutureTaskGetBlocksUntilDone();

    std::cout << "=== TestResumeDoesNotLeakCounts ===\n";
    TestResumeDoesNotLeakCounts();
    TestTasksNotLostDuringNormalOperation();

    std::cout << "=== TestStress ===\n";
    TestStress();
    std::cout << "main finished" << std::endl;
    return 0;
}
