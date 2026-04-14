/******************************************************************************
File: SortedList.c
Name: Adir Ozeri
Date: 26-10-2025
Reviewer: Daniel N.
******************************************************************************/
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */

#ifndef NDEBUG
#include <stdio.h> /* debug fprint */
#endif
#include "SortedList.h"

#define SUCCESS 0
#define FAILURE 1

#define TRUE 1
#define FALSE 0
#define MATCHED 0

	
struct SortedList
{
	compare_func_t cmp_func;
	dllist_t* list;
};

typedef struct MatcherRapper
{
	is_match_func_t original_matcher;
	void* original_param;
} match_rapper_t;

static int new_matcher(const void* list_data, const void* param_rapper);
static sort_iterator_t IterConstructor(dll_iterator_t dll_iterator, sort_list_t* list);


sort_list_t* SortedListCreate(compare_func_t cmp)
{
	sort_list_t* slist;
	assert(NULL != cmp);
	
	slist = malloc(sizeof(*slist));
	if (NULL == slist)
	{
		return NULL;
	}

	slist->list = DLLCreate();
	if (NULL == slist->list)
	{
		free(slist);
		return NULL;
	}
	
	slist->cmp_func = cmp;
		
	return slist;
}

void SortedListDestroy(sort_list_t* list)
{	
	assert(NULL != list);
	
	DLLDestroy(list->list);
	
	list->list = NULL;
	list->cmp_func = NULL;


	free(list);
	
}

int SortedListIsEmpty(const sort_list_t* list)
{
	assert(NULL != list);
	
	return DLLIsEmpty(list->list);
}

size_t SortedListSize(const sort_list_t* list)
{
	assert(NULL != list);
	
	return DLLSize(list->list);
}

sort_iterator_t SortedListBegin(sort_list_t* list)
{
	
	
	assert(NULL != list);
	
	
	return IterConstructor(DLLBegin(list->list), list);
}

/*************************SortedListEnd*******************************************/


sort_iterator_t SortedListEnd(sort_list_t* list)
{
	
	assert(NULL != list);
	

	return IterConstructor(DLLEnd(list->list), list);
}
/*************************SortedListInsert*******************************************/

sort_iterator_t SortedListInsert(sort_list_t* list, const void* data)
{
	sort_iterator_t ret_iter = {NULL};
	dll_iterator_t diter = NULL;
	
	ret_iter = SortedListBegin(list);
	
	assert(NULL != list);
	
	while (!SortedListIsEqual(ret_iter, SortedListEnd(list)) &&  (list->cmp_func)(SortedListGetData(ret_iter), data) < 0)
	{
		ret_iter = SortedListNext(ret_iter);
	}		
	
	diter = DLLInsert(list->list, data, ret_iter.iter);
	if (DLLEnd(list->list) == diter)
	{
		return SortedListEnd(list);
	}

	return IterConstructor(diter, list);
}

/*************************SortedListRemoveAt*******************************************/


sort_iterator_t SortedListRemoveAt(sort_iterator_t to_remove)
{
	assert(NULL != to_remove.iter);
		
	return IterConstructor(DLLRemoveAt(to_remove.iter), to_remove.list_id);
}

/*************************SortedListPopFront*******************************************/


void* SortedListPopFront(sort_list_t* list)
{
	void* poped_data;
	
	assert(NULL != list);
	
	poped_data = DLLGetData(DLLBegin(list->list));
	DLLPopFront(list->list);
	
	return poped_data;
}


/*************************SortedListPopBack*******************************************/


void* SortedListPopBack(sort_list_t* list)
{
	void* poped_data;
	
	assert(NULL != list);
	poped_data = DLLGetData(DLLPrev(DLLEnd(list->list)));
	DLLPopBack(list->list);
	
	return poped_data;
}

/*************************SortedListGetData*******************************************/


void* SortedListGetData(const sort_iterator_t current)
{
	assert(NULL != current.iter);
	
	return DLLGetData(current.iter);
}


/*************************SortedListNext*******************************************/

sort_iterator_t SortedListNext(const sort_iterator_t current)
{
	assert(NULL != current.iter);

	return IterConstructor(DLLNext(current.iter), current.list_id);
}


/*************************SortedListPrev*******************************************/


sort_iterator_t SortedListPrev(const sort_iterator_t current)
{
	assert(NULL != current.iter);

	return IterConstructor(DLLPrev(current.iter), current.list_id);
}

int SortedListIsEqual(const sort_iterator_t cmp1, const sort_iterator_t cmp2)
{
	assert(NULL != cmp1.iter);
	assert(NULL != cmp2.iter);
	
	#ifndef NDEBUG
	if (cmp1.list_id != cmp2.list_id)
	{
		return 0;
	}
	#endif 
	return cmp1.iter == cmp2.iter;
}

sort_iterator_t SortedListFind(const sort_list_t* list, sort_iterator_t from, sort_iterator_t to, void* to_find)
{
	
	assert(NULL != list);
	assert(NULL != to_find);
	assert(NULL != from.iter);
    assert(NULL != to.iter);

	return IterConstructor(DLLFind(from.iter, to.iter, list->cmp_func , to_find), (sort_list_t*)list);
}
	
/*************************SortedListFindIf*******************************************/

sort_iterator_t SortedListFindIf(sort_iterator_t from, sort_iterator_t to,\
								 is_match_func_t is_matcher, void* param)
{
	match_rapper_t new_matcher_as_param;
	
	assert(NULL != from.iter);
    assert(NULL != to.iter);
    assert(NULL != is_matcher);
	
	new_matcher_as_param.original_matcher = is_matcher;
	new_matcher_as_param.original_param = param;
	
	from.iter = DLLFind(from.iter, to.iter, new_matcher, &new_matcher_as_param);
	
	return from;
} 

/*************************SortedListForEach*******************************************/


int SortedListForEach(sort_iterator_t from, sort_iterator_t to, op_func_t op, void* param)
{	
assert(NULL != from.iter);
    assert(NULL != to.iter);
    assert(NULL != from.iter);
    assert(NULL != op);
	
	return DLLForEach(from.iter, to.iter, op, param);
}

void SortedListsMerge(sort_list_t* list1, sort_list_t* list2)
{
	sort_iterator_t iter1;
	sort_iterator_t iter2;
	sort_iterator_t from;
	sort_iterator_t to;
	sort_iterator_t where;
	
	assert(NULL != list1);
	assert(NULL != list2);
	assert(list1->cmp_func == list2->cmp_func);
	
	iter1 = SortedListBegin(list1);
	iter2 = SortedListBegin(list2);
	
	while (!SortedListIsEmpty(list2)) /*where is in list1 so movine from list2 to list1*/
	{
		from = iter2;
		while (!SortedListIsEqual(iter1, SortedListEnd(list1)) &&                       /* if not reached end of list1 move where untill*/
		       0 > list1->cmp_func(SortedListGetData(iter1), SortedListGetData(iter2))) /* iter2 > iter1          */
		{
			iter1 = SortedListNext(iter1);
		}
		
		where = iter1;
		
		while (
		!SortedListIsEqual(iter2, SortedListEnd(list2)) && /* not reached end of list2 and  */
		(SortedListIsEqual(iter1, SortedListEnd(list1))	|| 0 >= list1->cmp_func(SortedListGetData(iter2), SortedListGetData(iter1)))) /*iter1 has reached the end or iter2 <= iter1 */
		{
			iter2 = SortedListNext(iter2);
		}
		
		to = iter2;
		
		DLLSplice(from.iter, to.iter, where.iter);
	}
}

static int new_matcher(const void* list_data, const void* param_rapper)
{
	const match_rapper_t* rapper = (const match_rapper_t*)param_rapper;
	
	return !(rapper->original_matcher(list_data, rapper->original_param));
}

static sort_iterator_t IterConstructor(dll_iterator_t dll_iterator, sort_list_t* list)
{
	sort_iterator_t it;
	it.iter = dll_iterator;
#ifndef NDEBUG
	it.list_id = list;
#endif
	return it;
}