/******************************************************************************
File: DLL.c
Name: Adir Ozeri
Date: 26-10-2025
Reviewer: Roi C.
******************************************************************************/
#include <stdio.h>
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */

#include "DLL.h"

#define SUCCESS 0
#define FAILURE 1

#define TRUE 1
#define FALSE 0
#define MATCHED 0

typedef struct DLLNode dll_node_t;

static int IsWhereInRange(dll_iterator_t from, const dll_iterator_t to, const dll_iterator_t where);
static int IsToAfterFrom(dll_iterator_t from, const dll_iterator_t to);
static int Counter(const void* data, void* param);

struct DLLNode
{
    void* data;
    dll_node_t* next;
    dll_node_t* prev;
};

struct DoublyLinkedList
{
    dll_node_t head;
    dll_node_t tail;
};

dllist_t* DLLCreate(void)
{
	dllist_t* list;

	list = malloc(sizeof(*list));
	if (NULL == list)
	{
		return NULL;
	}

	(list->head).next = &list->tail;
	(list->head).prev = NULL;
	(list->head).data = NULL;
	(list->tail).prev = &list->head;
	(list->tail).next = NULL;
	(list->tail).data = NULL;
		
	return list;
}

dll_iterator_t DLLInsert(dllist_t* list, const void* data, dll_iterator_t where)
{
	dll_node_t* node = NULL;
	
	assert(NULL != list);
	assert(NULL != where);
	
	node = malloc(sizeof(*node));
	if (NULL == node)
	{
		return DLLEnd(list);
	}
	
	node->data = (void*)data;
	node->next = where;
	node->prev = where->prev;
	
	where->prev->next = node;
	where->prev = node;
	
	return (dll_iterator_t)node;
}

dll_iterator_t DLLRemoveAt(dll_iterator_t to_remove)
{
	dll_node_t* tmp = NULL;
	assert(to_remove);
	tmp = to_remove->next;
	
	assert(NULL != to_remove);
	assert(NULL != to_remove->next);
	
	to_remove->prev->next = to_remove->next;
	to_remove->next->prev = to_remove->prev;
	free(to_remove);
	
	return tmp;
}

int DLLIsEmpty(const dllist_t* list)
{
	assert(NULL != list);
	
	return list->head.next == &list->tail;
}

size_t DLLSize(const dllist_t* list)
{
	size_t count = 0;
	
	assert(NULL != list);
	
	DLLForEach(DLLBegin(list), DLLEnd(list), Counter, &count);

	return count;
}

dll_iterator_t DLLBegin(const dllist_t* list)
{
	assert(NULL != list);
	
	return (dll_iterator_t)(list->head).next;
}

dll_iterator_t DLLEnd(const dllist_t* list)
{
	assert(NULL != list);
	
	return (dll_iterator_t)&list->tail;
}

void* DLLGetData(const dll_iterator_t current)
{
	assert(NULL != current);
	
	return current->data;
}

dll_iterator_t DLLNext(const dll_iterator_t current)
{
	assert(NULL != current); 
	assert(NULL != current->next);

	return current->next;
}

int DLLIsEqual(const dll_iterator_t cmp1, const dll_iterator_t cmp2) 
{
 	assert(NULL != cmp1);
	assert(NULL != cmp2);
	
	return cmp1 == cmp2;
}

dll_iterator_t DLLFind(const dll_iterator_t from, const dll_iterator_t to,\
						match_func_t matcher, void* param)
{
	dll_iterator_t it = NULL;
	
	assert(NULL != from);
	assert(NULL != to);
	assert(NULL != matcher);
	assert(IsToAfterFrom(from, to));
	for (it = from; !DLLIsEqual(it, to); it = DLLNext(it))
	{
		if (MATCHED == matcher(DLLGetData(it), param))
		{
			return it;
		}
	}
	
	return to;
}

int DLLForEach(dll_iterator_t from,const dll_iterator_t to,\
				op_func_t op,\
				void* param)
{
    dll_iterator_t it = NULL;
	
    assert(NULL != from);
    assert(NULL != to);
    assert(NULL != op);
    assert(TRUE == IsToAfterFrom(from, to));
    
    for (it = from; !DLLIsEqual(it, to); it = DLLNext(it))
    {
        if (SUCCESS != op(it->data, param))
        {
            return FAILURE;
        }
    }
    
    return SUCCESS;
}

ssize_t DLLMultiFind(const dll_iterator_t from, const dll_iterator_t to, match_func_t matcher, void* param, dllist_t* target)
{
    dll_iterator_t it = NULL;
    ssize_t total_found = 0;
    
    assert(NULL != from);
    assert(NULL != to);
    assert(NULL != matcher);
    assert(TRUE == IsToAfterFrom(from, to));
    
    for (it = from; !DLLIsEqual(it, to); it = DLLNext(it))
    {
        if (MATCHED == matcher(DLLGetData(it), param))
        {
            if (DLLIsEqual(DLLEnd(target), DLLPushBack(target, it->data)))
            {
                return -1;
            }
            ++total_found;        
        }
    }
    
    return total_found;
}
dll_iterator_t DLLSplice(dll_iterator_t from, dll_iterator_t to, dll_iterator_t where)
{
    dll_iterator_t to_prev = NULL;
    
    assert(NULL != from);
    assert(NULL != to);
    assert(NULL != where);
    
    #ifndef NDEBUG
    assert(TRUE == IsToAfterFrom(from, to));
    #endif
    
    if (from == to)
    {
        return to->prev;
    }
    
    if (where == to)
    {
        return to->prev;
    }
    
    to_prev = to->prev;
    
    from->prev->next = to;
    to->prev = from->prev;
    
    from->prev = where->prev;
    to_prev->next = where;
    
    where->prev->next = from;
    where->prev = to_prev;
    
    return where->prev;
}

dll_iterator_t DLLPushFront(dllist_t* list, const void* data)
{
	assert(NULL != list);
	
	return DLLInsert(list, data, DLLBegin(list));
}

dll_iterator_t DLLPushBack(dllist_t* list, const void* data)
{
	assert(NULL != list);
	
	return DLLInsert(list, data, DLLEnd(list));
}

dll_iterator_t DLLPopFront(dllist_t* list)
{
	assert(NULL != list);
	
	return DLLRemoveAt(DLLBegin(list));
}

dll_iterator_t DLLPopBack(dllist_t* list)
{
	assert(NULL != list);
	
	return DLLRemoveAt(DLLPrev(DLLEnd(list)));
}

#ifndef NDEBUG
static int IsWhereInRange(dll_iterator_t from, const dll_iterator_t to, const dll_iterator_t where)
{
    assert(NULL != from);
    assert(NULL != to);
    assert(NULL != where);
    assert(TRUE == IsToAfterFrom(from, to));
    
    while (!DLLIsEqual(from, to) && !DLLIsEqual(from, where))
    {
        from = DLLNext(from);
    }
    
    return DLLIsEqual(from, where) ? TRUE : FALSE;
}
#endif
static int IsToAfterFrom(const dll_iterator_t from, const dll_iterator_t to)
{
    dll_iterator_t curr = from;
    
    assert(NULL != from);
    assert(NULL != to);
    
    while (NULL != curr && !DLLIsEqual(curr, to))
    {
        curr = DLLNext(curr);
    }
	 
    return DLLIsEqual(curr, to) ? TRUE : FALSE;
}

static int Counter(const void* data, void* param)
{
    size_t* count = NULL;
    (void)data;  
	
    assert(NULL != param);
    
    count = (size_t*)param;
    *count += 1;
    
    return SUCCESS;
}

dll_iterator_t DLLPrev(const dll_iterator_t current)
{
	assert(NULL != current);
	assert(NULL != current->prev);

	return current->prev;
}

void DLLDestroy(dllist_t* list)
{
	assert(NULL != list);
	
	while (!DLLIsEmpty(list))
	{
		DLLRemoveAt(DLLBegin(list));
	}
	
	free(list);	
}