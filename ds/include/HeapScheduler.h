#ifndef __SCHEDULER_H__
#define __SCHEDULER_H__

#include <stddef.h> /*size_t*/
#include "ILRD_Uuid.h" /*ilrd_uuid_t*/

typedef struct Scheduler scheduler_t;

/*
struct Scheduler
{
    pqueue_t* pqueue; 
    task_t* curr_task;
    int is_remove_current;
    int is_stop;
}
*/

/**
 * Name: SchedulerCreate
 * 
 * Description:
 *   Creates a Scheduler
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  scheduler_t* - pointer to Scheduler on success, NULL on fail 
 */
scheduler_t* SchedulerCreate(void);

/**
 * Function Name: SchedulerDestroy    
 * 
 * Description:
 *   Destroys the Scheduler.
 * 
 * Parameters: 
 *   @param scheduler - pointer to a valid Scheduler
 * 
 *  Space Complexity: O(1) 
 *  Time Complexity: O(n) 
 * 
 */
void SchedulerDestroy(scheduler_t* scheduler);

/**
 * Function Name: SchedulerAdd    
 * 
 * Description:
 *   Adds a task to Scheduler, which will be executed after interval seconds from its addition to the scheduler. 
 *   Afterwards, will run the provided cleanup function.
 * 
 * Parameters: 
 *   @param scheduler - pointer to a valid Scheduler
 *   @param task_func - pointer to a valid task that will be executed. 
 *      return value is bool - whether it needs to be rescheduled (1) or not(0).
 *   @param param - parameter to pass to the task function
 *   @param cleanup - pointer to a valid cleanup function that will be executed after the task function
 *   @param cleanup_param - parameter to pass to cleanup
 *   @param interval - # of seconds after which the task function will be executed
 * 
 *  Space Complexity: O(1) 
 *  Time Complexity: O(n) 
 * 
 *  Returns:
 *  ilrd_uuid_t - valid UUID on success, or bad_uuid on fail.
 */
ilrd_uuid_t SchedulerAdd(scheduler_t* scheduler, int (*task_func)(void* param), void* param, 
                         void (*cleanup)(void* cleanup_param), void* cleanup_param, size_t interval);
                         
/**
 * Function Name: SchedulerRemove
 * 
 * Description:
 *   The function removes the task with the given uid.
 * 
 * Parameters:
 *   @param scheduler - pointer to a valid Scheduler
 *   @param uid - uid of a pending or active task. If a task removes itself it will be executed fully, but not rescheduled.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   0 on success, 1 on fail if uid was not related to a valid task.
 */
int SchedulerRemove(scheduler_t* scheduler, ilrd_uuid_t uid);

/**
 * Function Name: SchedulerClear   
 * 
 * Description:
 *   Empties the Scheduler. Keeps it valid, doesn't stop running current task.
 * 
 * Parameters: 
 *   @param scheduler - pointer to a valid Scheduler
 * 
 *  Space Complexity: O(1) 
 *  Time Complexity: O(n) 
 * 
 */
void SchedulerClear(scheduler_t* scheduler);

/**
 * Function Name: SchedulerSize
 * 
 * Description:
 *   Returns the size of the Scheduler, including the active task.
 * 
 * Parameters:
 *   @param scheduler - pointer to a valid Scheduler
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   size of Scheduler 
 * 
 */
size_t SchedulerSize(scheduler_t* scheduler);

/**
 * Name: SchedulerIsEmpty
 * 
 * Description:
 *   Checking whether the Scheduler is empty. Active task counts as being in the scheduler.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 *	Parameters:
 *   @param scheduler - pointer to a valid Scheduler
 *
 * 
 * Return:
 *		1 if scheduler is empty , 0 otherwise
*/
int SchedulerIsEmpty(scheduler_t* scheduler);

/**
 * Function Name: SchedulerRun
 * 
 * Description:
 *   Runs the tasks in the scheduler. Blocking. 
 *   Finishes running when it's empty.
 *   Tasks are executed given their designated timeframe or as soon as possible if timeframe passed
 * 
 * Parameters:
 *   @param scheduler - pointer to a valid Scheduler
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   0 on success, 1 on fail.
 */
int SchedulerRun(scheduler_t* scheduler);

/**
 * Function Name: SchedulerStop
 * 
 * Description:
 *   Stops the scheduler if it's running, completing the current task.
 * 
 * Parameters:
 *   @param scheduler - pointer to a valid Scheduler
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 */
void SchedulerStop(scheduler_t* scheduler);


#endif /*__SCHEDULER_H__*/