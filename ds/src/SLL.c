
/******************************************************************************
File: SLL.c
Name: Adir Ozeri
Date: 19-10-2025
Reviewer: 
******************************************************************************/
#include <stdio.h>
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */


#include "SLL.h"

#define SUCCESS 0
#define FAILURE 1
#define TRUE 1


typedef struct SLLNode sll_node_t;
static int Counter(const void* data, void* param);

struct SLLNode{
	void* data;
	sll_node_t* next;
};

struct LinkedList
{
    sll_node_t* head;
    sll_node_t* tail;
};

static sll_node_t* CreateNode(const void* data, const sll_node_t* next);

list_t* SLLCreate(void)
{
	sll_node_t* dummy_node;
	list_t* list;

	list = malloc(sizeof(list_t));
	if (NULL == list)
	{
		return NULL;
	}
	
	dummy_node = CreateNode(NULL, NULL);
	if (NULL == dummy_node)
	{
		free(list);
		return NULL;
	}
		
    list->head = dummy_node;
	list->tail = dummy_node;
	dummy_node->data = &(list->tail);
	
	return list;
}
/* sll_iterator_t SLLInsert(list_t* list, const void* data, sll_iterator_t where)
{
	sll_node_t* new_node = NULL;
	
	assert(list);
	assert(data);
	
	new_node = (sll_node_t*)malloc(sizeof(sll_node_t));
		
	if (NULL == new_node)
	{
		return list->tail;
	}
	
	if(where ==SLLEnd(list))
	{
		list->tail = new_node;
	}
	
	new_node->data = where->data;
	new_node->next = where->next;
	where->next = new_node;
	where->data = (void*)data;
	
	return where;
}
 */

sll_iterator_t SLLInsert(list_t* list, const void* data, sll_iterator_t where)
{
	sll_node_t* node = NULL;
	
	assert(NULL != list);
	assert(NULL != where);
	
	node = CreateNode(where->data,  where->next);
	if (NULL == node)
	{
		return list->tail;
	}
	
	if (list->tail == where)
	{
		list->tail = node;
	}
	
	where->data = (void*)data;
	where->next = node;
	
	return (sll_iterator_t)where;
}
 

/*  sll_iterator_t SLLRemoveAt(list_t* list, sll_iterator_t to_remove)
{
	sll_iterator_t node_free = NULL;
	assert(NULL != list);
	(void)list;

	assert(to_remove);
	assert(to_remove->next);
	
	node_free = to_remove->next;
	
	if(node_free->next == NULL)
	{
		((list_t*)(node_free->data))->tail = to_remove;
	}
	
	to_remove->data = to_remove->next->data;
	to_remove->next = to_remove->next->next;
	
	free(node_free);
	node_free = NULL;

	return to_remove;
} */


sll_iterator_t SLLRemoveAt(list_t* list, sll_iterator_t to_remove)
{
	sll_node_t* tmp = NULL;
	
	assert(NULL != list);
	assert(NULL != to_remove);
	assert(NULL != to_remove->next);

	if (to_remove->next->next == NULL)
	{
		list->tail = to_remove;
	}
		
	tmp = to_remove->next;
	to_remove->data = tmp->data;
	to_remove->next = tmp->next;
	
	free(tmp);
	
	return to_remove;
} 

void SLLDestroy(list_t* list)
{
	sll_iterator_t it = NULL;
	
	assert(NULL != list);
	
	it = SLLBegin(list);
	while (!SLLIsEmpty(list))
	{
		it = SLLRemoveAt(list, it);
	}
	
	free(it);
	free(list);	
}

int SLLIsEmpty(const list_t* list)
{
	assert(NULL != list);
	
	return list->head == list->tail;
}

size_t SLLSize(const list_t* list)
{
	size_t count = 0;
	
	assert(NULL != list);
	
	SLLForEach(SLLBegin(list), SLLEnd(list), Counter, &count);

	return count;
}

sll_iterator_t SLLBegin(const list_t* list)
{
	assert(NULL != list);
	
	return (sll_iterator_t)list->head;
}

sll_iterator_t SLLEnd(const list_t* list)
{
	assert(NULL != list);
	
	return (sll_iterator_t)list->tail;
}

void* SLLGetData(const sll_iterator_t current)
{
	assert(NULL != current);
	assert(NULL != current->data);
	
	return current->data;
}

sll_iterator_t SLLNext(const sll_iterator_t current)
{
	assert(NULL != current); 

	return current->next;
}

void SetData(sll_iterator_t current, void* data)
{
	assert(NULL != current);
	
	current->data = data;
}

int SLLIsEqual(const sll_iterator_t cmp1, const sll_iterator_t cmp2)
{
 	assert(NULL != cmp1);
	assert(NULL != cmp2);
	
	return cmp1 == cmp2;
}

sll_iterator_t SLLFind(const sll_iterator_t from, const sll_iterator_t to,\
				    match_func_t matcher, void* param)
{
	sll_iterator_t it = NULL;
	
	assert(NULL != from);
	assert(NULL != to);
	
	for (it = from; !SLLIsEqual(it, to); it = SLLNext(it))
	{
		if (TRUE == matcher(SLLGetData(it), param))
		{
			return it;
		}
	}
	
	return to;
}
int SLLForEach(const sll_iterator_t from, const sll_iterator_t to, op_func_t op, void* param)
{
    sll_iterator_t it = NULL;
    int status = SUCCESS;
    
    assert(NULL != from);
    assert(NULL != to);
    assert(NULL != op);
    
    for (it = from; !SLLIsEqual(it, to); it = SLLNext(it))
    {
        status = op(it->data, param);
        
        if (SUCCESS != status)
        {
            return status;
        }
    }
    
    return SUCCESS;
}


static sll_node_t* CreateNode(const void* data, const sll_node_t* next)
{
	sll_node_t* node = malloc(sizeof(sll_node_t));
	if (NULL == node)
	{
		return NULL;
	}
	
	node->data = (void*)data;
	node->next = (sll_node_t*)next;
	
	return node;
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
