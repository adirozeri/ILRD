/******************************************************************************
File: Scheduler.c
Name: Adir Ozeri
Date: 09-11-2025
Reviewer: Omer
******************************************************************************/
#include <assert.h> /* assert() */
#include <stdlib.h> /* malloc() */
#include <unistd.h> /* sleep */


#include "ILRD_Uuid.h"
#include "PriorityQueue.h"
#include "Scheduler.h"
#include "Task.h"

#define SUCCESS 0
#define FAILURE 1

#define RESCHEDULE 1

#define FALSE 0
#define TRUE 1
		   
struct Scheduler
{
    pqueue_t* pqueue;
    task_t* curr_task;
    int is_remove_current;
    int should_stop;
};

static int priority_cmp(const void* data1, const void* data2);
static int is_match(const void* data, void* param);

/*********************************SchedulerCreate*******************/

scheduler_t* SchedulerCreate(void)
{
	scheduler_t* scheduler = malloc(sizeof(*scheduler));
		
	if (NULL == scheduler)
	{
		return NULL;
	}
	
	scheduler->pqueue = PriorityQueueCreate(*priority_cmp);
	if (NULL == scheduler->pqueue)
	{
		free(scheduler);
		return NULL;
	}
	
	scheduler->curr_task = NULL;
	scheduler->is_remove_current = FALSE;
	scheduler->should_stop = FALSE;
	return scheduler;
}


/*********************************SchedulerDestroy*******************/


void SchedulerDestroy(scheduler_t* scheduler)
{
	task_t* task;
	assert(NULL != scheduler);
	assert(NULL != scheduler->pqueue);
	
	if (NULL != scheduler->curr_task)
	{
		TaskDestroy(scheduler->curr_task);
		scheduler->curr_task = NULL;
	}

	while (!PriorityQueueIsEmpty(scheduler->pqueue))
	{
		
		task = PriorityQueueDequeue(scheduler->pqueue);
		TaskDestroy(task);
	}
	
	PriorityQueueDestroy(scheduler->pqueue);
	free(scheduler);
}

/*********************************SchedulerAdd*******************/

ilrd_uuid_t SchedulerAdd(scheduler_t* scheduler, int (*task_func)(void* param), void* param, 
                         void (*cleanup)(void* cleanup_param), void* cleanup_param, size_t interval)
{
	task_t* task = NULL;
	
	assert(NULL != scheduler);
	assert(NULL != scheduler->pqueue);
	assert(NULL != task_func);
	assert(NULL != cleanup);
	
	task = TaskCreate(task_func, param, cleanup, cleanup_param, interval);
	if (NULL == task)
	{
		return bad_uuid;
	}
	
	if (FAILURE == TaskSetTime(task))
	{
		TaskDestroy(task);
		return bad_uuid;
	}		
	
	
	
	if (FAILURE == PriorityQueueEnqueue(scheduler->pqueue, task))
	{
		TaskDestroy(task);
	  	return bad_uuid;
	}
	
	/* return task->uuid;	 */
	return TaskGetUUID(task);	
}

/*********************************SchedulerRemove*******************/

int SchedulerRemove(scheduler_t* scheduler, ilrd_uuid_t uid)
{
	task_t* task = NULL;
	ilrd_uuid_t curr_task_uuid = TaskGetUUID(scheduler->curr_task);
	
	assert(NULL != scheduler);
    assert(NULL != scheduler->pqueue);
	
	if (NULL != scheduler->curr_task && is_match(&curr_task_uuid, &uid))
	{
		scheduler->is_remove_current = TRUE;
		return SUCCESS;
	} /* will simply not be returned to the queue on Run function */
	
	task = (task_t*)PriorityQueueErase(scheduler->pqueue, is_match, &uid);
	if(NULL == task)
	{
		return FAILURE;
	}/*task not found - nothing to destroy*/
	
	TaskDestroy(task);
	return SUCCESS;
}

/*********************************SchedulerClear*******************/

void SchedulerClear(scheduler_t* scheduler)
{
	task_t* task = NULL;
	
	assert(NULL != scheduler);
    assert(NULL != scheduler->pqueue);
	
	while (!PriorityQueueIsEmpty(scheduler->pqueue))
	{
		task = PriorityQueueDequeue(scheduler->pqueue);
		TaskDestroy(task);
	}
	
	if (NULL != scheduler->curr_task)
	{
		scheduler->is_remove_current = TRUE;
	}


}


/*********************************SchedulerSize*******************/

size_t SchedulerSize(scheduler_t* scheduler)
{
	assert(NULL != scheduler);
    assert(NULL != scheduler->pqueue);
	
	return PriorityQueueSize(scheduler->pqueue) + (scheduler->curr_task != NULL);
}

/*********************************SchedulerIsEmpty*******************/

int SchedulerIsEmpty(scheduler_t* scheduler)
{
	assert(NULL != scheduler);
    assert(NULL != scheduler->pqueue);
	
	return scheduler->curr_task != NULL ? FALSE : PriorityQueueIsEmpty(scheduler->pqueue);
}

/*********************************SchedulerRun*******************/

int SchedulerRun(scheduler_t* scheduler)
{
	int is_reschedule = FALSE;
	time_t run_start_time = 0;
	
	assert(NULL != scheduler);
    assert(NULL != scheduler->pqueue);
	
	scheduler->should_stop = FALSE;
	while (!scheduler->should_stop && !PriorityQueueIsEmpty(scheduler->pqueue)) 
	{
		
		run_start_time = time(NULL);
		
		scheduler->curr_task = PriorityQueueDequeue(scheduler->pqueue);
		
		if ((time_t)-1 == run_start_time)
		{			
			TaskDestroy(scheduler->curr_task);
			return FAILURE;
		}
		
		sleep(TaskGetTimeToRun(scheduler->curr_task)- run_start_time <= 0 ? 0 : TaskGetTimeToRun(scheduler->curr_task) - run_start_time);
		
		is_reschedule = TaskExecute(scheduler->curr_task);
		
		if (RESCHEDULE ==  is_reschedule && !scheduler->is_remove_current)
		{
			if (FAILURE == PriorityQueueEnqueue(scheduler->pqueue, scheduler->curr_task) || FAILURE == TaskSetTime(scheduler->curr_task))
			{
				TaskDestroy(scheduler->curr_task);
				scheduler->curr_task = NULL;
				return FAILURE;
			}
		}
		else
		{
			TaskDestroy(scheduler->curr_task);
		}
		
		scheduler->curr_task = NULL;
		scheduler->is_remove_current = FALSE;
		
	}
	scheduler->should_stop = TRUE;
	
	return SUCCESS;
}


/*********************************SchedulerStop*******************/

void SchedulerStop(scheduler_t* scheduler)
{
	assert(NULL != scheduler);
    
	scheduler->should_stop = TRUE;
}

/*************************priority_cmp*****************************/
static int priority_cmp(const void* data1, const void* data2)
{
	return TaskGetTimeToRun((task_t*)data2) - TaskGetTimeToRun((task_t*)data1);
	/* data2 before data1 */
}

/*************************is_match*****************************/
static int is_match(const void* data, void* param)
{
	return ILRD_UUIDIsEqual(*(ilrd_uuid_t*)data, *(ilrd_uuid_t*)param);
}


