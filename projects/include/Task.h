#ifndef __TASK_H__
#define __TASK_H__

#include <stddef.h> /* size_t */
#include <time.h>   /* time_t */
#include "ILRD_Uuid.h"

typedef struct Task task_t;


/**
 * Function Name: TaskCreate
 * 
 * Description:
 *   Creates a new task with the specified function, cleanup handler, and interval.
 *   Generates a unique UUID for the task.
 * 
 * Parameters:
 *   @param function       - pointer to task function to execute, returns non-zero to reschedule
 *   @param param          - parameter to pass to the task function
 *   @param cleanup        - pointer to cleanup function
 *   @param cleanup_param  - parameter to pass to the cleanup function
 *   @param interval       - time interval in seconds for task execution
 * 
 * Space Complexity: O(1)
 * Time Complexity:  O(1)
 * 
 * Returns:
 *   Pointer to newly created task on success, NULL on failure.
 */
task_t* TaskCreate(
    int (*function)(void* param),        void* param, 
    void (*cleanup)(void* cleanup_param), void* cleanup_param, 
    size_t interval);

/**
 * Function Name: TaskDestroy
 * 
 * Description:
 *   Destroys a task and frees its allocated memory.
 * 
 * Parameters:
 *   @param task - pointer to a valid task
 * 
 * Space Complexity: O(1)
 * Time Complexity:  O(1)
 * 
 * Returns:
 *   None.
 */
void TaskDestroy(task_t* task);

/**
 * Function Name: TaskSetTime
 * 
 * Description:
 *   Sets the task's execution time based on current time plus interval.
 *   Updates the time_to_run field in the task structure.
 * 
 * Parameters:
 *   @param task - pointer to a valid task
 * 
 * Space Complexity: O(1)
 * Time Complexity:  O(1)
 * 
 * Returns:
 *   0 on success, 1 on failure (time() error).
 */
int TaskSetTime(task_t* task);

/**
 * Function Name: TaskGetTime
 * 
 * Description:
 *   Retrieves the scheduled execution time of the task.
 * 
 * Parameters:
 *   @param task - pointer to a valid task
 * 
 * Space Complexity: O(1)
 * Time Complexity:  O(1)
 * 
 * Returns:
 *   The time_to_run value of the task.
 */
size_t TaskGetTimeToRun(task_t* task);

/**
 * Function Name: TaskGetUUID
 * 
 * Description:
 *   Retrieves the UUID of the task.
 * 
 * Parameters:
 *   @param task - pointer to a valid task
 * 
 * Space Complexity: O(1)
 * Time Complexity:  O(1)
 * 
 * Returns:
 *   The UUID of the task.
 */
ilrd_uuid_t TaskGetUUID(task_t* task);

/**
 * Function Name: TaskExecute
 * 
 * Description:
 *   Executes the task function with its parameter.
 * 
 * Parameters:
 *   @param task - pointer to a valid task
 * 
 * Space Complexity: O(1)
 * Time Complexity:  depends on the task function
 * 
 * Returns:
 *   Non-zero if task should be rescheduled, zero otherwise.
 */
int TaskExecute(task_t* task);


#endif /* __TASK_H__ */