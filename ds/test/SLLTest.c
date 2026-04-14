#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */
#include <stdlib.h>
#include "SLL.h"

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"


#define SUCCESS 0
#define FAILURE 1



static int SizeTMatcher(const void* data, void* param);
static int SizeTSum(const void* data, void* param);

void ListPrint(list_t* list)
{
	sll_iterator_t it;
	printf("========PrintingLlist========\n");
	for (it = SLLBegin(list); !(SLLIsEqual(it,SLLEnd(list))); it = SLLNext(it))
	{
		printf("|%p(%ld)|\n",(void*)it,*(size_t*)(SLLGetData(it)));
	}
	printf("=============================\n");
}

void TestInsert()
{
	list_t* list = SLLCreate();
	sll_iterator_t iter, it;
	size_t count = 0;
	size_t i = 0;
	size_t size = 5;
	size_t p[10] = {0,1,2,3,4,5,6,7,8,9};
	size_t expected[7] = {0,1,2,7,3,4,8};
	size_t failed_tests = 0;
	
	printf(MAGENTA "Started SLLInsert \n" RESET);
	iter = SLLBegin(list);
	
	
	for (i=0; i<size; ++i)
	{
		iter = SLLInsert(list, &p[i], iter);
	}
	SLLInsert(list, &p[7], (sll_iterator_t)SLLNext(SLLNext(SLLNext(SLLBegin(list)))));
	
	
	SLLInsert(list, &p[8], (sll_iterator_t)SLLEnd(list));
	if (SLLSize(list) != size+2)
	{
		printf("SLLSize has failed");
	}
	i=0;
	for (it = SLLBegin(list); !SLLIsEqual(it, SLLEnd(list)); it = SLLNext(it))
	{
		if (*(size_t*)SLLGetData(it) != expected[i])
		{
			printf("%ld != %ld\n",*(size_t*)SLLGetData(it), expected[i]);
			++failed_tests;
		}
		++i;
	}
	SLLDestroy(list);
	printf(failed_tests ? RED   "Num of SLLInsert cases failed: %ld\n" RESET : 
                          GREEN "All SLLInsert Tests Passed!\n"        RESET, failed_tests);
	
	
}

void TestRemove()
{
	list_t* list = SLLCreate();
	
	sll_iterator_t iter;
	size_t i = 0;
	size_t size = 9;
	size_t p[10] = {0,1,2,3,4,5,6,7,8,9};
	size_t expected[7] = {1,2,4,5,6,7,8};
	
	sll_iterator_t to_remove = NULL;
	
	size_t failed_tests = 0;
	iter = SLLBegin(list);
	printf(MAGENTA "Started SLLRemoveAt \n" RESET);
	for (i=0; i<size; ++i)
	{
		iter = SLLInsert(list, &p[i], iter);
	}
	to_remove = SLLBegin(list);
	SLLRemoveAt(list, to_remove);

	to_remove = SLLNext(SLLNext(SLLBegin(list)));
	SLLRemoveAt(list, to_remove);
	
	i=0;
	for (iter = SLLBegin(list); !SLLIsEqual(iter, SLLEnd(list)); iter = SLLNext(iter))
	{
		if (*(size_t*)SLLGetData(iter) != expected[i])
		{
			printf("%ld != %ld\n",*(size_t*)SLLGetData(iter), expected[i]);
			++failed_tests;
		}
		++i;
	}
	
	SLLDestroy(list);
	printf(failed_tests ? RED   "Num of SLLRemoveAt cases failed: %ld\n" RESET : 
                          GREEN "All SLLRemoveAt Tests Passed!\n"        RESET, failed_tests);
	
}

void TestFind()
{
	list_t* list = SLLCreate();
	
	sll_iterator_t iter, from, to;
	size_t i = 0;
	size_t size = 9;
	size_t p[10] = {0,1,2,3,4,5,6,7,8,9};
	size_t expected[10] = {0,1,2,3,4,5,6,7,8,9};
	
	size_t failed_tests = 0;
	iter = SLLBegin(list);
	
	printf(MAGENTA "Started Find \n" RESET);
	
	for (i=0; i<size; ++i)
	{
		iter = SLLInsert(list, &p[i], iter);
	}
	
	i = 0;
	from = SLLBegin(list);
	to = SLLEnd(list);
	
	
	for (iter = SLLBegin(list); !SLLIsEqual(iter, SLLEnd(list)); iter = SLLNext(iter))
	{
		
		if (*(size_t*)SLLGetData(SLLFind(from, to, SizeTMatcher, (void*)&i)) != i)
		{
			printf("match = %ld != param = %ld\n",*(size_t*)SLLGetData(SLLFind(from, to, SizeTMatcher, (void*)&i)), i);
			++failed_tests;
		}
		++i;
	}

	SLLDestroy(list);
	printf(failed_tests ? RED   "Num of Find cases failed: %ld\n" RESET : 
                          GREEN "All Find Tests Passed!\n"        RESET, failed_tests);
	
	
	
}
void TestForEach(void)
{
    list_t* list = NULL;
    sll_iterator_t iter = NULL;
    sll_iterator_t from = NULL;
    sll_iterator_t to = NULL;
    size_t i = 0;
    size_t size = 10;
    size_t p[10] = {0,1,2,3,4,5,6,7,8,9};
    size_t sum = 0;
    size_t count = 0;
    size_t expected_sum = 45;
    size_t expected_count = 10;
    size_t failed_tests = 0;
    
    list = SLLCreate();
    
    if (NULL == list)
    {
        printf(RED "Failed to create list\n" RESET);
        return;
    }
    
    printf(MAGENTA "Started TestForEach \n" RESET);
    
    iter = SLLBegin(list);
    
    for (i = 0; i < size; ++i)
    {
        iter = SLLInsert(list, &p[i], iter);
    }

    
    from = SLLBegin(list);
    to = SLLEnd(list);
    
    if (SUCCESS != SLLForEach(from, to, SizeTSum, &sum))
    {
        ++failed_tests;
    }
    
    if (expected_sum != sum)
    {
        ++failed_tests;
    }
    
    SLLDestroy(list);
    
    printf(failed_tests ? RED   "Num of TestForEach cases failed: %ld\n" RESET : 
                          GREEN "All TestForEach Tests Passed!\n"        RESET, failed_tests);
}


int main()
{
	TestInsert();
	TestForEach();
	TestFind();
	TestRemove(); 
	/* 
	
	*/
	
	return 1;	
}

static int SizeTMatcher(const void* data, void* param)
{
	return (*(size_t*)data == *(size_t*)param);
}

static int SizeTSum(const void* data, void* param)
{
    
    assert(NULL != data);
    assert(NULL != param);

    *(size_t*)param += *(size_t*)data;;
    
    return SUCCESS;
}