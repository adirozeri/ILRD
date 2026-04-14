#include <string.h>
#include <stdio.h>
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <time.h>

#include "HeapScheduler.h"
#include "Task.h"

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"

#define SUCCESS 0
#define FAILURE 1

typedef int (*func_ptr)(void* param);
typedef void (*clean_func_ptr)(void* param);
typedef struct adder_param
{
	scheduler_t* scheduler;
	func_ptr function;
	void* paramer; 
	clean_func_ptr cleanup_func;
	void* clean_param;
	size_t interval;
} my_param_t;



static void VoidCleanup(void* param)
{
	(void)param;
	
}

static int Printer(void* str)
{
	printf("Printer prints: %s\n", (char*)str);
	
	return 1;
}

static int Adder(void* param)
{
	my_param_t* s = (my_param_t*)param;
	SchedulerAdd(s->scheduler, s->function, s->paramer, s->cleanup_func, s->clean_param, s->interval);
	return 1;
}

static int Sizer(void* param)
{
	my_param_t* s = (my_param_t*)param;
	printf("********** Size is: %ld\n", SchedulerSize(s->scheduler));
	return 1;
}

static int IsEmpty(void* param)
{
	my_param_t* s = (my_param_t*)param;
	printf("############ IsEmpty is: %d\n", SchedulerIsEmpty(s->scheduler));
	return 1;
}

static int Stopper(void* param)
{
	my_param_t* s = (my_param_t*)param;
	printf("++++++++++++ Stopper\n");
	SchedulerStop(s->scheduler);
	return 1;
}

static my_param_t FunctionParamCreator(scheduler_t* sch, func_ptr function, void* paramer, clean_func_ptr cleanup_func, void* clean_param, size_t interval)
{
	my_param_t param;
	param.scheduler = sch;
	param.function = function;
	param.paramer = paramer;
	param.cleanup_func = cleanup_func;
	param.clean_param = clean_param;
	param.interval = interval;
	return param;
}
int main()
{
	scheduler_t* sch = SchedulerCreate();
	char* stringer1 = "i am 1";
	char* stringer2 = "i am 2";
	
	my_param_t param1;
	my_param_t param2;
	int cleanup_param = 1;
	ilrd_uuid_t uid1;
	param1 = FunctionParamCreator(sch, Printer, stringer1, VoidCleanup, &cleanup_param, 4);
	SchedulerAdd(sch, Adder, (void*)&param1, VoidCleanup, &cleanup_param, 5);
	/* 
	*/
	param2 = FunctionParamCreator(sch, Printer, stringer2, VoidCleanup, &cleanup_param, 2);
	SchedulerAdd(sch, Adder, (void*)&param2, VoidCleanup, &cleanup_param, 10);
	
	SchedulerAdd(sch, Sizer, (void*)&param2, VoidCleanup, &cleanup_param, 2);
	SchedulerAdd(sch, IsEmpty, (void*)&param2, VoidCleanup, &cleanup_param, 2);
	SchedulerAdd(sch, Stopper, (void*)&param2, VoidCleanup, &cleanup_param, 10);
	/* SchedulerRemove(sch, uid1); */
	
	printf("starting scheduler\n");
	SchedulerRun(sch);
	printf("end scheduler\n");
	SchedulerDestroy(sch);
	
	
    return 0;
}