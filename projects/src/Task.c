/******************************************************************************
File: Task.c
Name: Adir Ozeri
Date: 11-11-2025
Reviewer: Omer
******************************************************************************/

#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */

#include "Task.h"

#define SUCCESS 0
#define FAILURE 1

#define TRUE 1
#define FALSE 0
#define MATCHED 0

struct Task
{
    ilrd_uuid_t uuid;
    int (*function)(void* param);
    void* param;
    void (*cleanup)(void* cleanup_param);
    void* cleanup_param;
    size_t interval;
    time_t time_to_run;
};

/*************************TaskCreate*****************************/


task_t* TaskCreate(
			   int (*function)(void* param),        void* param, 
			   void (*cleanup)(void* cleanup_param), void* cleanup_param, 
			   size_t interval)
				{
				   task_t* task = malloc(sizeof(task_t));
				   
				   assert(NULL != function);
				   assert(NULL != cleanup);
	
				   if (NULL == task)
				   {
					   return NULL;
				   }

				   task->uuid = GetILRD_UUID();
				   if (ILRD_UUIDIsEqual(bad_uuid, task->uuid))
				   {
					   free(task);
					   return NULL;
				   }
				   
				   task->function = function;
				   task->param = param;
				   task->cleanup = cleanup;
				   task->cleanup_param = cleanup_param;
				   task->interval = interval;
				   
				   return task;
			   }

/*************************TaskDestroy*****************************/


void TaskDestroy(task_t* task)
{
	assert(NULL != task);
	
	free(task);
}


/*************************TaskSetTime*****************************/

int TaskSetTime(task_t* task)
{
	time_t timestamp;
	
	assert(NULL != task);
	
	timestamp = time(NULL);
    if (timestamp == (time_t)-1)
    {
	  	return FAILURE;
    }
	
    task->time_to_run = task->interval + timestamp;
	
	return SUCCESS;
}

/*************************TaskGetTime*****************************/


size_t TaskGetTimeToRun(task_t* task)
{
	assert(NULL != task);
	
	return task->time_to_run;
}

ilrd_uuid_t TaskGetUUID(task_t* task)
{
	assert(NULL != task);
	
	return task->uuid;
}

int TaskExecute(task_t* task)
{
	int is_reschedule = 0;
	
	assert(NULL != task);
	assert(!ILRD_UUIDIsEqual(bad_uuid, task->uuid));

	is_reschedule = task->function(task->param);
	task->cleanup(task->cleanup_param);
	
	return is_reschedule;
}