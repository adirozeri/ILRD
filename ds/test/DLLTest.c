#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */
#include <stdlib.h>
#include "DLL.h"

#define RESET_BUFFER(buffer) memset((buffer), 0, sizeof((buffer)));
#define INT_READ_FROM_BUFFER(b) *(int*)(&(b))

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))

#define SUCCESS 0
#define FAILURE 1

/* int arr[20] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19}; */
/* static void PrintNode(dll_iterator_t node);
static void ListPrint(dllist_t* list); */
static int ListCompare(dllist_t* list, size_t expected[]);
static int Match(const void* data, const void* param);
static int SizeTSum(const void* data, void* param);
/* static void ListPrint(dllist_t* list)
{
	dll_iterator_t it;
	printf("========PrintingLlist========\n");
	for (it = DLLBegin(list); !(DLLIsEqual(it,DLLEnd(list))); it = DLLNext(it))
	{
		PrintNode(it);
	}
	printf("=============================\n");
}
static void PrintNode(dll_iterator_t node)
{
	if (DLLNext(node) == NULL)
	{
		printf("|%p(Dummy)|\n",(void*)node);
		return;
	}
	
	printf("|%p(%ld)|\n",(void*)node,*(size_t*)(DLLGetData(node)));
	
} */

static int ListCompare(dllist_t* list, size_t expected[])
{
	dll_iterator_t iter;
	size_t i = 0;
	size_t failed_tests = 0;
	
	for (iter = DLLBegin(list); !DLLIsEqual(iter, DLLEnd(list)); iter = DLLNext(iter))
	{
		if (*(size_t*)DLLGetData(iter) != expected[i])
		{
			printf("%ld != %ld\n",*(size_t*)DLLGetData(iter), expected[i]);
			++failed_tests;
		}
		++i;
	}
		return failed_tests;
}
void TestInsertRemove()
{
	dllist_t* list = DLLCreate();
	dll_iterator_t iter, it;
	size_t count = 0;
	size_t i = 0;
	size_t size = 5;
	size_t p[10] = {0,1,2,3,4,5,6,7,8,9};
	size_t expected[7] = {4,3,2,7,1,0,8};
	size_t failed_tests = 0;
	
	TEST_START(DLLInsert);
	iter = DLLBegin(list);
	
	
	for (i=0; i<size; ++i)
	{
		iter = DLLInsert(list, &p[i], iter);
	}
	DLLInsert(list, &p[7], (dll_iterator_t)DLLNext(DLLNext(DLLNext(DLLBegin(list)))));
	
	
	DLLInsert(list, &p[8], (dll_iterator_t)DLLEnd(list));
	
	
	if (DLLSize(list) != size+2)
	{
		printf("DLLSize has failed");
	}
	i=0;
	failed_tests = ListCompare(list, expected);
	
	/* ListPrint(list); */
	iter = DLLBegin(list);
	
	for (i = 1; i < size+2; ++i)
	{
		/* PrintNode(iter);    */
		iter = DLLRemoveAt(iter);
		failed_tests += ListCompare(list, (expected + i));
		/* ListPrint(list); */
	}
	/* ListPrint(list); */
	DLLDestroy(list);
	TEST_RESULT(TestInsertRemove, failed_tests);
}

void TestSplice()
{
	dll_iterator_t iter, it;
	dll_iterator_t from, to, where,where_to;
	size_t count = 0;
	size_t i = 0;
	size_t size = 15;
	size_t p[15] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14};
	size_t expected[15] = {14,13,10,9,12,11,8,7,6,5,4,3,2,1,0};
	size_t expected2[15] = {12,11,14,13,10,9,8,7,6,5,4,3,2,1,0};
	size_t expected3[15] = {12,11,10,9,8,7,6,5,4,3,2,1,0,14,13};
	size_t expected4[15] = {14,13,12,11,10,9,8,7,6,5,4,3,2,1,0};
	size_t failed_tests = 0;
	
	
	/* ============================================================ */
	/* ===================Simple Splice============================ */
	/* ============================================================ */
	/* ============================================================ */
	dllist_t* list = DLLCreate();
	TEST_START(Simple Splice);
	
	iter = DLLBegin(list);
	
	
	/* simple splice */
	for (i=0; i<size; ++i)
	{
		iter = DLLInsert(list, &p[i], iter);
	}
	
	from = DLLNext(DLLNext(DLLBegin(list)));
	to = DLLNext(DLLNext(from));
	where = DLLNext(DLLNext(to));
	where_to = DLLPrev(to);
	/* 
	PrintNode(from);
	PrintNode(to);
	PrintNode(where);
	 */
	if (!DLLIsEqual(where_to,DLLSplice(from, to, where)))
	{
		printf("return node of splice functino is not correct\n");
		++failed_tests;
	}
	failed_tests += ListCompare(list, expected);
	/* ListPrint(list); */
	
	
	
	
	TEST_RESULT(Simple Splice, failed_tests);
	DLLDestroy(list);
	/* ============================================================ */
	/* ===================Start of List Splice===================== */
	/* ============================================================ */
	/* ============================================================ */
	TEST_START(Start of List Splice);
	list = DLLCreate();
	iter = DLLBegin(list);
	
	
	/* simple splice */
	for (i=0; i<size; ++i)
	{
		iter = DLLInsert(list, &p[i], iter);
	}
	
	from = DLLBegin(list);
	to = DLLNext(DLLNext(from));
	where = DLLNext(DLLNext(to));
	where_to = DLLPrev(to);
	/*
	PrintNode(from);
	PrintNode(to);
	PrintNode(where);
	*/
	if (!DLLIsEqual(where_to,DLLSplice(from, to, where)))
	{
		printf("return node of splice functino is not correct\n");
		++failed_tests;
	}
	failed_tests += ListCompare(list, expected2);
	/* 
	ListPrint(list);
	*/
	
	
	
	TEST_RESULT(Start of List Splice, failed_tests);
	DLLDestroy(list);
	
	/* ============================================================ */
	/* ===============End of List Splice=========================== */
	/* ============================================================ */
	/* ============================================================ */
	TEST_START(End of List Splice);
	list = DLLCreate();
	iter = DLLBegin(list);
	
	
	/* simple splice */
	for (i=0; i<size; ++i)
	{
		iter = DLLInsert(list, &p[i], iter);
	}
	
	from = DLLBegin(list);
	to = DLLNext(DLLNext(from));
	where = DLLEnd(list);
	where_to = DLLPrev(to);
	/*
	PrintNode(from);
	PrintNode(to);
	PrintNode(where);
	*/
	if (!DLLIsEqual(where_to,DLLSplice(from, to, where)))
	{
		printf("return node of splice functino is not correct\n");
		++failed_tests;
	}
	failed_tests += ListCompare(list, expected3);
	/* 
	ListPrint(list);
	*/
	
	TEST_RESULT(End of List Splice, failed_tests);
	
	DLLDestroy(list);
	
	/* ============================================================ */
	/* ===============Empty Splice================================== */
	/* ============================================================ */
	/* ============================================================ */
	TEST_START(Empty Splice);
	list = DLLCreate();
	iter = DLLBegin(list);
	
	
	/* simple splice */
	for (i=0; i<size; ++i)
	{
		iter = DLLInsert(list, &p[i], iter);
	}
	
	from = DLLNext(DLLNext(DLLBegin(list)));
	to = from;
	where = DLLNext(DLLNext(to));
	where_to = DLLPrev(to);
	/*
	*/
	/* 
	PrintNode(from);
	PrintNode(to);
	PrintNode(where);
	ListPrint(list); */
	if (!DLLIsEqual(where_to,DLLSplice(from, to, where)))
	{
		printf("return node of splice functino is not correct\n");
		++failed_tests;
	}
	failed_tests += ListCompare(list, expected4);
	/* ListPrint(list); */
	/* 
	*/
	
	TEST_RESULT(Empty Splice, failed_tests);
	
	DLLDestroy(list);
}

void TestMultiFind()
{
	dll_iterator_t iter, it;
	dll_iterator_t from, to, where,where_to;
	size_t count = 0;
	size_t i = 0;
	size_t size = 15;
	size_t p[15] = {0,1,2,3,4,2,6,2,8,9,10,11,12,13,14};
	ssize_t count_find = -1;
	size_t failed_tests = 0;
	dllist_t* list = DLLCreate();
	dllist_t* target = DLLCreate();
	int param = 2;
	
	
	/* ============================================================ */
	/* ===================TestMultiFind============================ */
	/* ============================================================ */
	/* ============================================================ */
	TEST_START(TestMultiFind);
	
	iter = DLLBegin(list);
	
	
	/* simple splice */
	for (i=0; i<size; ++i)
	{
		iter = DLLInsert(list, &p[i], iter);
	}
	
	/* ListPrint(list); */
	
	from = DLLBegin(list);
	to = DLLNext(DLLNext(from));
/* 	PrintNode(from);
	PrintNode(to); */
	
	count_find = DLLMultiFind(from, to, Match, &param, target);
	/* printf("found values: %ld\n", count_find); */
	failed_tests += -1 == count_find;
	
	DLLDestroy(target);
	
	
	DLLDestroy(list);
	TEST_RESULT(TestMultiFind, failed_tests);
	TEST_START(TestMultiFind);
	
}

void TestForEach(void)
{
    dllist_t* list = NULL;
    dll_iterator_t iter = NULL;
    dll_iterator_t from = NULL;
    dll_iterator_t to = NULL;
    size_t i = 0;
    size_t size = 10;
    size_t p[10] = {0,1,2,3,4,5,6,7,8,9};
    size_t sum = 0;
    size_t count = 0;
    size_t expected_sum = 45;
    size_t expected_count = 10;
    size_t failed_tests = 0;
    
    list = DLLCreate();
    
	TEST_START(TestForEach);
    iter = DLLBegin(list);
    
    for (i = 0; i < size; ++i)
    {
        iter = DLLInsert(list, &p[i], iter);
    }

    
    from = DLLBegin(list);
    to = DLLEnd(list);
    
    if (SUCCESS != DLLForEach(from, to, SizeTSum, &sum))
    {
        ++failed_tests;
    }
    
    if (expected_sum != sum)
    {
        ++failed_tests;

    }
    
    DLLDestroy(list);
    
    
	TEST_RESULT(TestForEach, failed_tests);
}


int main()
{
	TestMultiFind();
	TestSplice();
	TestInsertRemove(); 

	TestForEach();
	/* 
	
	*/
	return 0;
}

static int Match(const void* data, const void* param)
{
	return *(int*)param - *(int*)data;
}

static int SizeTSum(const void* data, void* param)
{
    
    assert(NULL != data);
    assert(NULL != param);

    *(size_t*)param += *(size_t*)data;;
    
    return SUCCESS;
}