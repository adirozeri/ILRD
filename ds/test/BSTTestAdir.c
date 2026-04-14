#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */
#include <stdlib.h>

#include "BST.h"


#define RESET_BUFFER(buffer) memset((buffer), 0, sizeof((buffer)));
#define INT_READ_FROM_BUFFER(b) *(int*)(&(b))

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))
			
#define SIZE 10			
static int Compare(const void* data1, void* data2);
static void PrintSorted(BST_t* tree);
static int Counter(const void* data1, void* data2);
void TestInsertRemove()
{
	BST_t* tree = BSTCreate(Compare);
	bst_iterator_t curr = BSTBegin(tree);
	bst_iterator_t end_iter = BSTBegin(tree);
	int a[8] = {0,5,1,7,9,2,6,8};
	int new_max = 999;
	int new_min = -111;
	int new_mid = 4;
	int sorted[11] = {-111,0,1,2,4,5,6,7,8,9,999};
	size_t i = 0;
	size_t failed_count = 0;
	
	for (i = 0; i < 8; i++)
	{
		BSTInsert(tree, &a[i]);
	}
	
	
	/* ***************************************** */
	
	TEST_START(TestInsertRemove);
	
	BSTInsert(tree, &new_max);
	BSTInsert(tree, &new_mid);
	BSTInsert(tree, &new_min);
	i = 0;
	end_iter = BSTEnd(tree);
	for (curr = BSTBegin(tree); !BSTIsSameIter(curr, end_iter); curr = BSTNext(curr))
	{
		if (*(int*)BSTGetData(curr) != sorted[i])
		{
			printf("error %d != %d\n", *(int*)BSTGetData(curr) , sorted[i]);
			failed_count = 1;
		}
		i++;
	}
	
	TEST_RESULT(TestInsertRemove, failed_count);
	
	/* ***************************************** */
	BSTDestroy(tree);
}

void TestFind()
{
	BST_t* tree = BSTCreate(Compare);
	bst_iterator_t find_iter = {0};
	int a[8] = {0,5,1,7,9,2,6,8};
	int to_find1 = 0;
	int to_find2 = 9;
	int to_find3 = 6;
	int to_find4 = 234;
	size_t i = 0;
	size_t failed_count = 0;
	
	for (i = 0; i < 8; i++)
	{
		BSTInsert(tree, &a[i]);
	}
	
	/* ***************************************** */
	TEST_START(TestFind);
	
	
	/* *****************Test 1************************ */
	find_iter = BSTFind(tree, &to_find1);
	
	if (!BSTIsSameIter(find_iter,BSTEnd(tree)))
	{
		if (*(int*)BSTGetData(find_iter) != to_find1)
		{
			printf("found wrong value %d\n", to_find1);
			failed_count = 1;
		}
	}
	else
	{
		printf("did not find existing %d\n", to_find1);
		failed_count = 1;
	}
	
	/* *****************Test 2************************ */
	
	find_iter = BSTFind(tree, &to_find2);
	
	if (!BSTIsSameIter(find_iter,BSTEnd(tree)))
	{
		if (*(int*)BSTGetData(find_iter) != to_find2)
		{
			printf("found wrong value %d\n", to_find2);
			failed_count = 1;
		}
	}
	else
	{
		printf("did not find existing %d\n", to_find2);
		failed_count = 1;
	}
	
	/* *****************Test 3************************ */
	
	find_iter = BSTFind(tree, &to_find3);
	
	if (!BSTIsSameIter(find_iter,BSTEnd(tree)))
	{
		if (*(int*)BSTGetData(find_iter) != to_find3)
		{
			printf("found wrong value %d\n", to_find3);
			failed_count = 1;
		}
	}
	else
	{
		printf("did not find existing %d\n", to_find3);
		failed_count = 1;
	}
	
	/* *****************Test not exist************************ */
	
	find_iter = BSTFind(tree, &to_find4);
	
	if (!BSTIsSameIter(find_iter,BSTEnd(tree)))
	{
		printf("found wrong value %d\n", to_find4);
		failed_count = 1;
	}
	
	TEST_RESULT(TestFind, failed_count);
	/* ***************************************** */
	BSTDestroy(tree);
}

void TestSimpleBuildDestroy()
{
	BST_t* tree = BSTCreate(Compare);
	int a[2] = {0,4};
	size_t i = 0;
	size_t failed_count = 0;
	
	TEST_START(TestSimpleBuildDestroy);
	
	for (i = 0; i < 2; i++)
	{
		BSTInsert(tree, &a[i]);
	}
	TEST_RESULT(TestSimpleBuildDestroy, failed_count);

	BSTDestroy(tree);
}

void TestPrevNextBeginEnd()
{
	BST_t* tree = BSTCreate(Compare);
	bst_iterator_t node = BSTBegin(tree);
	int a[8] = {0,5,3,7,9,4,6,8};
	int sorted[9] = {0,3,4,5,6,7,8,9};
	size_t i = 0;
	size_t failed_count = 0;
	
	
		for (i = 0; i < 8; i++)
	{
		BSTInsert(tree, &a[i]);
	}
	
	
	
	/* ***************************************** */
	
	TEST_START(TestPrevNextBeginEnd);
	
	node = BSTBegin(tree);
	for (i = 0; i < 8; i++)
	{
		if (*(int*)BSTGetData(node) != sorted[i])
		{
			printf("error %d != %d\n", *(int*)BSTGetData(node) , sorted[i]);
			failed_count = 1;
		}
		node = BSTNext(node);
	}
	
	node = BSTEnd(tree);
	for (i = 0; i < 8; i++)
	{
		node = BSTPrev(node);	
		if (*(int*)BSTGetData(node) != sorted[8-i-1])
		{
			printf("error %d != %d\n", *(int*)BSTGetData(node) , sorted[8-i-1]);
			failed_count = 1;
		}
	}
	TEST_RESULT(TestPrevNextBeginEnd, failed_count);
	
	/* ***************************************** */
	BSTDestroy(tree);
}

void TestForEach()
{
	BST_t* tree = BSTCreate(Compare);
	bst_iterator_t from = {0};
	bst_iterator_t to = {0};
	bst_iterator_t end_iter = {0};
	bst_iterator_t curr = {0};
	int a[8] = {0,5,3,7,9,4,6,8};
	int sorted[9] = {0,3,4,5,6,7,8,9};
	size_t i = 0;
	size_t failed_count = 0;
	int param = 0;
	
	
		for (i = 0; i < 8; i++)
	{
		BSTInsert(tree, &a[i]);
	}
	
	
	
	/* ***************************************** */
	
	TEST_START(TestForEach);
	
	from = BSTBegin(tree);
	to = BSTEnd(tree);
	
	BSTForEach(from, to, Counter, &param);
	
	if (param != 8)
	{
		failed_count = 1;
	}


	TEST_RESULT(TestForEach, failed_count);
	
	/* ***************************************** */
	BSTDestroy(tree);
}


int main()
{
	/* 
	*/
	TestFind();
	TestSimpleBuildDestroy();
	TestInsertRemove();
	TestPrevNextBeginEnd();
	TestForEach();
	return 0;
}

static int Compare(const void* data1, void* data2)
{
	return *(int*)data2 - *(int*)data1;
}

static int Counter(const void* data1, void* param)
{
	++(*(int*)param);
	return 0;
}

static void PrintSorted(BST_t* tree)
{
	size_t i = 0;
	bst_iterator_t node = BSTBegin(tree);

	node = BSTBegin(tree);
	for (i = 0; i < BSTSize(tree); i++)
	{
		printf("in tree: %d\n", *(int*)BSTGetData(node));		
		node = BSTNext(node);
	}
}
