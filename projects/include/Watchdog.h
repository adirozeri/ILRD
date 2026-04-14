#ifndef __WATCHDOG_H__
#define __WATCHDOG_H__

#include <stddef.h> /*size_t*/

#define WatchdogPath "/home/adir/git/projects/bin/debug/WD.out"
typedef enum WatchdogStatus
{
	WD_SUCCESS,
	WD_START_ERROR,
    WD_FORK_ERROR,
    WD_EXEC_ERROR,
    WD_THREAD_ERROR,
    WD_SEM_ERROR,
    WD_SCHED_ERROR,
    WD_ALLOC_ERROR
}wd_status_t;

/* miss_tolerance = 0 ==> no misses are allowed */
wd_status_t WatchdogStart(char *argv[], size_t interval, size_t miss_tolerance);

void WatchdogStop(void);

#endif /* __WATCHDOG_H__ */