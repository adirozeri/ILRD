#define _POSIX_C_SOURCE 199309L

#include "Scheduler.h"
#include "Task.h"
/* 
#include <time.h>
#include <sys/wait.h>
*/
#include <stdio.h>
#include <signal.h>/* siginfo_t SIGUSR1  struct sigaction*/
#include <unistd.h> /* getpid */

int g_smoke_detector_triggered = 0;
int g_emergency_button_triggered = 0;

static void TimeFire(int sig, siginfo_t* info, void* context)
{
    
    struct timespec now;
    long elapsed_ms;
    
    (void)sig;
    (void)context;
    
    printf("------------ Time Fire ----------------\n");
    clock_gettime(CLOCK_MONOTONIC, &now);
    elapsed_ms = (now.tv_sec * 1000) + (now.tv_nsec / 1000000);
    
    printf("Signal received at: %ld ms\n", elapsed_ms);
    printf("Sent value: %d\n", info->si_value.sival_int);
    printf("---------------------------------------\n");

}

static void FireSignalHandler(int sig, siginfo_t* info, void* context)
{
    TimeFire(sig, info,  context);
}

static int FireAlarmTask(void* param)
{
    union sigval value;
    struct timespec ts;
    (void)param;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    value.sival_int = (int)((ts.tv_sec * 1000) + (ts.tv_nsec / 1000000));
    /* printf("FireAlarmTask: Sent value: %d\n", value.sival_int); */

    sigqueue(getpid(), SIGUSR1, value);

    return 0;
}
static void VoidCleanup(void* param)
{
	(void)param;
}

int main()
{
    scheduler_t* sch = SchedulerCreate();
    size_t i = 0;
    struct sigaction sa;
    sa.sa_sigaction = FireSignalHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_SIGINFO;

    if (0 != sigaction(SIGUSR1, &sa, NULL))
    {
        perror("sigaction1");
        return 1;
    }
    for (i = 0; i < 2; ++i)
	{
        SchedulerAdd(sch, FireAlarmTask, NULL, VoidCleanup, NULL, 1);
    }
    SchedulerRun(sch);
    printf("***************************\n");
    printf("****  Sceduler ended   ****\n");
    printf("***************************\n");
    return 0;
}