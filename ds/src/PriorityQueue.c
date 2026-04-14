/******************************************************************************
File: PriorityQueue.c
Name: Adir Ozeri
Date: 06-11-2025
Reviewer: Nadav
******************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <assert.h> /* assert() */

#include "SortedList.h"
#include "PriorityQueue.h"

#define SUCCESS 0
#define FAILURE 1

struct PriorityQueue
{
	sort_list_t* slist;
};

pqueue_t* PriorityQueueCreate(compare_func_t compare_func)
{
	pqueue_t* queue;
	
	assert(NULL != compare_func);
	
	queue = malloc(sizeof(pqueue_t));
	if (NULL == queue)
	{
		return NULL;
	}
	queue->slist = SortedListCreate(compare_func);
	if (NULL == queue->slist)
	{
		free(queue);
		return NULL;
	} 
	return queue;
}

void PriorityQueueDestroy(pqueue_t* pqueue)
{
	assert(NULL != pqueue);
	assert(pqueue->slist);
	
	SortedListDestroy(pqueue->slist);
	free(pqueue);
}

int PriorityQueueEnqueue(pqueue_t* pqueue, const void* data)
{
	assert(NULL != pqueue);
	
	if (SortedListIsEqual(SortedListEnd(pqueue->slist),SortedListInsert(pqueue->slist, data)))
	{
		return FAILURE;
	}	
	return SUCCESS;
}

void* PriorityQueueDequeue(pqueue_t* pqueue)
{
	return SortedListPopBack(pqueue->slist);
}

void* PriorityQueuePeek(const pqueue_t* pqueue)
{
	assert(NULL != pqueue);
	
	return SortedListGetData(SortedListPrev(SortedListEnd(pqueue->slist)));
}

int PriorityQueueIsEmpty(const pqueue_t* pqueue)
{
	assert(NULL != pqueue);
	
	return(SortedListIsEmpty(pqueue->slist));
}

size_t PriorityQueueSize(const pqueue_t* pqueue)
{
	assert(NULL != pqueue);
	
	return SortedListSize(pqueue->slist);
}

void PriorityQueueClear(pqueue_t* pqueue)
{
	assert(NULL != pqueue);
	
	while (!PriorityQueueIsEmpty(pqueue))
	{
		PriorityQueueDequeue(pqueue);
	}
}

void* PriorityQueueErase(pqueue_t* pqueue, is_match_func_t match_func, void* param)
{
	sort_iterator_t found_iter = {0};
	void* tmp = NULL;
	
	assert(NULL != pqueue);
	assert(NULL != match_func);
	
	found_iter = SortedListFindIf(SortedListBegin(pqueue->slist), SortedListEnd(pqueue->slist), match_func, param);
	if (SortedListIsEqual(found_iter, SortedListEnd(pqueue->slist)))
	{
		return NULL;
	}
	
	tmp = SortedListGetData(found_iter);
	SortedListRemoveAt(found_iter);
	
	return tmp;
}
