#define _POSIX_C_SOURCE 200112L /* struct sigaction */
#include <stdlib.h>  /* malloc exit strtol atexit */
#include <time.h> /* time */
#include <assert.h> /* assert */
#include <stdio.h> /* printf stderr fprintf stdin*/
#include <semaphore.h> /* sem_post sem_getvalue sem_open sem_t sem_wait SEM_WAIT*/
#include <fcntl.h> /* For O_* constants */
#include <signal.h>/* siginfo_t SIGUSR1  struct sigaction*/
#include <pthread.h>
#include <unistd.h> /* getpid */
#include <semaphore.h>
#include <string.h> /* strlen */
#include <errno.h>

#include "Scheduler.h"
#include "Watchdog.h"
#include "Watchdog_internal.h"

#ifdef DEBUG
#define LOG(msg) printf(msg)
#else
#define LOG(msg) printf(msg)
#endif

#define YELLOW_BG "\033[43m"
#define RESET "\033[0m"
#define RED_BG "\033[41m"
#define TOTAL_INTERNAL_ARGS 6


volatile sig_atomic_t alive_g = 1;

static void* ThreadStart(void* param);
static int UserCheck(void* param);
static wd_status_t InitializeHandlers();
static int ResetSemaphore(sem_t* sem);
static int CopyOldArgs(char** old_args, size_t interval, size_t miss_tolerance);
static void GenerateUniqueSemName();
static int ForkWDProcess(void);

static wd_status_t InitializeWatchdog(void)
{
    if (-1 == ResetSemaphore(g_params.sem_thread) || -1 == ResetSemaphore(g_params.sem_proc))
    {
        LOG("Semaphore failed during initialization\n");
        return WD_SEM_ERROR;
    }
    
    if (WD_SUCCESS != ForkWDProcess())
    {
        SemCleanup();
        free(g_params.new_args);
        g_params.new_args = NULL;
        return WD_FORK_ERROR;
    }
    
    SemWaitSafe(g_params.sem_proc);
    
    return WD_SUCCESS;
}

wd_status_t WatchdogStart(char *argv[], size_t interval, size_t miss_tolerance)
{
    wd_status_t status;

    assert(NULL != argv);
    assert(0 < interval);
    assert(0 < miss_tolerance);
    GenerateUniqueSemName();
    if (WD_SUCCESS != SetSemaphores())
    {
        return WD_SEM_ERROR;
    }
    

    g_params.param.interval = interval;
    g_params.param.tolerance = miss_tolerance;
    if (WD_SUCCESS != CopyOldArgs(argv, interval, miss_tolerance))
    {
        SemCleanup();
        return WD_ALLOC_ERROR;
    }
    status = InitializeWatchdog();
    if (WD_SUCCESS != status)
    {
        return status;
    }

    if (0 != pthread_create(&g_params.wd_thread, NULL, ThreadStart, NULL))
    {
        LOG("Thread error: WatchdogStart\n");
        return WD_THREAD_ERROR;
    }
    pthread_detach(g_params.wd_thread);
    
    return WD_SUCCESS;
}

wd_status_t SetSemaphores(void)
{
    if ((g_params.sem_thread = sem_open(g_params.name_sem_thread, O_CREAT, 0644, 0)) == SEM_FAILED)
    {   
        LOG("lib Semaphore error\n");
        return WD_SEM_ERROR;
    }

    if ((g_params.sem_proc = sem_open(g_params.name_sem_proc, O_CREAT, 0644, 0)) == SEM_FAILED)
    {
        LOG("lib Semaphore error\n");
        return WD_SEM_ERROR;
    }

    return WD_SUCCESS;
}

wd_status_t InitializeScheduler(int (*Check)(void* param))
{
    g_params.sched = SchedulerCreate();
    if (NULL == g_params.sched)
    {
        return WD_SCHED_ERROR;
    }

    if (ILRD_UUIDIsEqual(SchedulerAdd(g_params.sched, Send, NULL, Cleanup, NULL, g_params.param.interval), bad_uuid))
    {
        LOG("Scheduler error: Send\n");
        return WD_SCHED_ERROR;
    }

    if (ILRD_UUIDIsEqual(SchedulerAdd(g_params.sched, Check, NULL, Cleanup, NULL, g_params.param.interval), bad_uuid))
    {
        LOG("Scheduler error: Check\n");
        return WD_SCHED_ERROR;
    }

    return WD_SUCCESS;
}

void WatchdogStop(void)
{
    assert(NULL != g_params.sched);
    assert(0 != g_params.param.pid);
    SchedulerStop(g_params.sched);

    kill(g_params.param.pid, SIGUSR2);
    waitpid(g_params.param.pid, NULL, 0);
    
    SemCleanup();
    SchedulerDestroy(g_params.sched);
    g_params.sched = NULL;

    free(g_params.new_args);
    g_params.new_args = NULL;
}

void SemCleanup(void)
{
    if (NULL != g_params.sem_thread)
    {
        sem_close(g_params.sem_thread);
        sem_unlink(g_params.name_sem_thread);
        g_params.sem_thread = NULL;
    }
    
    if (NULL != g_params.sem_proc)
    {
        sem_close(g_params.sem_proc);
        sem_unlink(g_params.name_sem_proc);
        g_params.sem_proc = NULL;
    }
}

void SchedulerCleanup(void)
{
    if (NULL != g_params.sched)
    {
        SchedulerStop(g_params.sched);
        SchedulerDestroy(g_params.sched);
        g_params.sched = NULL;
    }
}

void AtExitCleanup(void)
{
    SchedulerCleanup();
    SemCleanup();


}

int SemWaitSafe(sem_t* sem)
{
    int result;
    
    assert(NULL != sem);
    
    while (-1 == (result = sem_wait(sem)))
    {
        if (EINTR != errno)
        {
            LOG("sem_wait failed: err number\n");
            return -1;
        }
    }
    
    return 0;
}

int SemPostSafe(sem_t* sem)
{
    assert(NULL != sem);
    
    if (-1 == sem_post(sem))
    {
        LOG("sem_post failed\n");
        return -1;
    }
    
    return 0;
}

void HandlerSend(int sig)
{
    (void)sig;
    alive_g = 0;
}

int Send(void* param)
{
    (void)param;
    kill(g_params.param.pid, SIGUSR1);
    
    return 1;
}

void Cleanup(void* param)
{
    (void)param;
}

static int ForkWDProcess(void)
{
    pid_t pid = fork();
    
    if ((pid) < 0)
    {
        LOG("Fork failed\n");
        return WD_FORK_ERROR;
    }

    if (0 == pid)
    {
        if (-1 == execv(WatchdogPath, g_params.new_args))
        {                
            LOG("exec failed\n");
            _exit(EXIT_FAILURE);
        }
    }
    g_params.param.pid = pid;
    return WD_SUCCESS;
}

static wd_status_t InitializeHandlers()
{
    struct sigaction sa;

    sa.sa_handler = HandlerSend;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (0 != (sigaction(SIGUSR1, &sa, NULL)))
    {
        LOG("sigaction failed.\n");

        return WD_START_ERROR;
    }
    return WD_SUCCESS;

}

static int UserCheck(void* param)
{
    pid_t pid;
    int status;

    (void)param;

    if (alive_g <= (int)(g_params.param.tolerance))
    {
        ++alive_g;
    }
    else
    {

        alive_g = 1;
        SchedulerStop(g_params.sched);
        SchedulerDestroy(g_params.sched);

        kill(g_params.param.pid, SIGKILL);
        waitpid(g_params.param.pid, NULL, 0);
        sleep(1);

        status = InitializeWatchdog();
        if (WD_SUCCESS != status)
        {
            return status;
        }

        status = InitializeScheduler(UserCheck);
        if (WD_SUCCESS != status)
        {
            LOG("Failed to reinitialize scheduler during recovery\n");
            return WD_SCHED_ERROR;
        }

        SemPostSafe(g_params.sem_thread);
        if(0 != SchedulerRun(g_params.sched))
        {
            printf("WD Failed to run Scheduler\n");
        }
    }

    return 1;
}

static void* ThreadStart(void* param)
{
    wd_status_t status;
    (void)param;
    status = InitializeHandlers();
    if (WD_SUCCESS != status)
    {
        LOG("Failed to initialize handlers in thread\n");
        return NULL;
    }
    
    status = InitializeScheduler(UserCheck);
    if (WD_SUCCESS != status)
    {
        LOG("Failed to initialize scheduler in thread\n");

        return NULL;
    }
    SemPostSafe(g_params.sem_thread);
    
    if(0 != SchedulerRun(g_params.sched))
    {
        printf("Thread Failed to run Scheduler\n");
    }
 
    return NULL;
}

static int ResetSemaphore(sem_t* sem)
{
    int result;
    
    assert(NULL != sem);
    
    while ((result = sem_trywait(sem)) == 0);
    
    if (EAGAIN != errno) 
    {
        LOG("sem_trywait fail in ResetSemaphore.\n");

        return -1;
    }
    
    return 0;
}

static int CopyOldArgs(char** user_args, size_t interval, size_t tolerance)
{
    size_t user_arg_count = 0;
    size_t i = 0;
    static char buffer_pid[20] = {'\0'};
    static char buffer_miss_tolerance[20] = {'\0'};
    static char buffer_interval[20] = {'\0'};

    assert(NULL != user_args);
    while (user_args[user_arg_count] != NULL)
    {
        ++user_arg_count;
    }

    g_params.new_args = malloc((user_arg_count + TOTAL_INTERNAL_ARGS + 1) * sizeof(char*));
    if (NULL == (g_params.new_args))
    {
        LOG("Memory allocation failed: new_args\n");
        return WD_ALLOC_ERROR;
    }

    snprintf(buffer_interval, sizeof(buffer_interval), "%ld", interval);
    snprintf(buffer_miss_tolerance, sizeof(buffer_miss_tolerance), "%ld", tolerance);
    snprintf(buffer_pid, sizeof(buffer_pid), "%d", getpid());

    g_params.new_args[0] = "/home/adir/git/projects/bin/debug/WD.out";
    g_params.new_args[1] = buffer_pid;
    g_params.new_args[2] = buffer_miss_tolerance;
    g_params.new_args[3] = buffer_interval;
    g_params.new_args[4] = g_params.name_sem_thread;
    g_params.new_args[5] = g_params.name_sem_proc;

    

    for (i = 0; i < user_arg_count; ++i)
    {
        g_params.new_args[i + TOTAL_INTERNAL_ARGS] = user_args[i];
    }
    
    g_params.new_args[user_arg_count + TOTAL_INTERNAL_ARGS] = NULL;
    return WD_SUCCESS;
}

static void GenerateUniqueSemName()
{
    pid_t pid = getpid();
    size_t max_len = 5;
    assert(0 < max_len);
    
    sprintf(g_params.name_sem_proc, "sem_%s_%d",   "proces", pid);
    sprintf(g_params.name_sem_thread, "sem_%s_%d", "thread", pid);
}