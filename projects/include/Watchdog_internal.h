#ifndef __WATCHDOGINTERNAL_H__
#define __WATCHDOGINTERNAL_H__

#include <sys/types.h>  /* pid_t */
#include <time.h>       /* time_t */
#include <semaphore.h>  /* sem_t */
#include <pthread.h>
#include "Scheduler.h"
#include "Watchdog.h"
typedef struct SchdulerParam
{
    pid_t pid;
    size_t tolerance;
    time_t interval;
} sched_param_t;
struct {
    sched_param_t param;
    scheduler_t* sched;
    pthread_t wd_thread;
    sem_t* sem_thread;
    sem_t* sem_proc;
    char name_sem_thread[32];
    char name_sem_proc[32];
    char** new_args;
} g_params;



void SemCleanup(void);
void AtExitCleanup(void);
void SchedulerCleanup(void);
wd_status_t InitializeScheduler(int (*Check)(void* param));

void HandlerSend(int sig);
wd_status_t SetSemaphores();
int SemWaitSafe(sem_t* sem);
int SemPostSafe(sem_t* sem);

int Send(void* param);
void Cleanup(void* param);

#endif /* __WATCHDOGINTERNAL_H__ */