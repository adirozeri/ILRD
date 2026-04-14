/******************************************************************************
File: Heap_PQ.c
Name: Adir Ozeri
Date: 07-12-2025
Reviewer: 
******************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <assert.h> /* assert() */

#include "Heap.h"
#include "Heap_PQ.h"

#define SUCCESS 0
#define FAILURE 1

struct PQ_Heap
{
	heap_t* heap;
};

pq_heap_t* PQ_HeapCreate(heap_cmp_t compare_func)
{
	pq_heap_t* queue;
	
	assert(NULL != compare_func);
	
	queue = malloc(sizeof(pq_heap_t));
	if (NULL == queue)
	{
		return NULL;
	}
	queue->heap = HeapCreate(compare_func);
	if (NULL == queue->heap)
	{
		free(queue);
		return NULL;
	} 
	return queue;
}

void PQ_HeapDestroy(pq_heap_t* pqueue)
{
	assert(NULL != pqueue);
	assert(pqueue->heap);
	
	HeapDestroy(pqueue->heap);
	free(pqueue);
}

int PQ_HeapEnqueue(pq_heap_t* pqueue, const void* data)
{
	assert(NULL != pqueue);
	
	if (HeapInsert(pqueue->heap, data))
	{
		return FAILURE;
	}	
	return SUCCESS;
}

void* PQ_HeapDequeue(pq_heap_t* pqueue)
{
    void* poped = NULL;

    assert(pqueue);
    assert(pqueue->heap);

    poped = HeapPeek(pqueue->heap);
    HeapPop(pqueue->heap);

	return poped;
}

void* PQ_HeapPeek(const pq_heap_t* pqueue)
{
	assert(pqueue);
    assert(pqueue->heap);
	
	return HeapPeek(pqueue->heap);
}

int PQ_HeapIsEmpty(const pq_heap_t* pqueue)
{
	assert(pqueue);
    assert(pqueue->heap);
	
	return HeapIsEmpty(pqueue->heap);
}

size_t PQ_HeapSize(const pq_heap_t* pqueue)
{
	assert(pqueue);
    assert(pqueue->heap);
	
	return HeapSize(pqueue->heap);
}

void PQ_HeapClear(pq_heap_t* pqueue)
{
	assert(pqueue);
    assert(pqueue->heap);
	
	while (!HeapIsEmpty(pqueue->heap))
	{
		HeapPop(pqueue->heap);
	}
}

void* PQ_HeapErase(pq_heap_t* pqueue, heap_is_match_t match_func, void* param)
{
	void* tmp = NULL;
	
	assert(pqueue);
    assert(pqueue->heap);
	
	return HeapRemove(pqueue->heap, match_func, param);
}
