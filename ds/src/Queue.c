/******************************************************************************
File: Queue.c
Name: Adir Ozeri
Date: 22-10-2025
Reviewer: Daniel N.
******************************************************************************/
#include <assert.h> /* assert() */
#include <stdlib.h> /* malloc() */

#include "Queue.h"
#include "SLL.h"

#define SUCCESS 0
#define FAILURE 1

struct Queue
{
    list_t* list;
};

queue_t* QueueCreate(void)
{
	queue_t* q = malloc(sizeof(queue_t*));
	
	if (q == NULL)
	{
		return NULL; 
	}
	q->list = SLLCreate();
	if (NULL == q->list)
	{
		free(q);
		return NULL;
	}
	
	return q;
}
void QueueDestroy(queue_t* q)
{
	assert(NULL != q);
	
	SLLDestroy(q->list);
	free (q);
}

int QueueEnqueue(queue_t* q, const void* new_element)
{
	sll_iterator_t tmp = NULL;
	
	assert(NULL != q);
	assert(new_element != q);
	
	tmp = SLLInsert(q->list, new_element, SLLEnd(q->list));
			
	return SLLIsEqual(SLLEnd(q->list), tmp);
}

void QueueDequeue(queue_t* q)
{
	assert(NULL != q);
	
	SLLRemoveAt(q->list, SLLBegin(q->list));
}

void* QueuePeek(const queue_t* q)
{
	assert(NULL != q);
	
	return SLLGetData(SLLBegin(q->list));
}

int QueueIsEmpty(const queue_t* q)
{
	assert(NULL != q);
	
	return SLLIsEmpty(q->list);
}

size_t QueueCount(const queue_t* q)
{
	assert(NULL != q);
	
	return SLLSize(q->list);
}

