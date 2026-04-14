/***********************************************************************
File name: BSTTest.c
Author: Daniel Nekrassov
Reviewer: Chaya Teitelbaum
Date:2025-11-24
***********************************************************************/

#include "TestUtils.h"
#include "BST.h"

#define TOTAL_SIZE (size_t)10

static int CmpIntParam(const void* data1, void* data2)
{	
	assert(NULL != data1);
	assert(NULL != data2);
	
	return *(int*)data1 - *(int*)data2;
}

static int SumInts(const void* data, void* param)
{
	*(int*)param += *(int*)data;
	return SUCCESS;
}

static void TestBSTCreate()
{
	int expected_int = 0;
	int test_int = 0;
	size_t test_size_t = 0;
	size_t expected_size_t = 0;

	BST_t* tree = BSTCreate(CmpIntParam);
	
	if (NULL == tree)
	{
		ALLOC_FAIL();
		return;
	}
	
	test_int = BSTIsEmpty(tree);
	expected_int = TRUE;
	PrintTestCompare("TestBSTCreate - IsEmpty", 1, &test_int, &expected_int, INT);
	
	test_size_t = BSTSize(tree);
	expected_size_t = 0;
	PrintTestCompare("TestBSTCreate - Size", 1, &test_size_t, &expected_size_t, SIZE_T);
	
	BSTDestroy(tree);
}

static void TestBSTSingleElement()
{
	int num = rand();
	int expected_int = 0;
	int test_int = 0;
	size_t test_size_t = 0;
	size_t expected_size_t = 0;
	bst_iterator_t iter = {NULL};

	BST_t* tree = BSTCreate(CmpIntParam);
	
	if (NULL == tree)
	{
		ALLOC_FAIL();
		return;
	}
	
	iter = BSTInsert(tree, &num);
	
	if (BSTIsSameIter(iter, BSTEnd(tree)))
	{
		ALLOC_FAIL();
		BSTDestroy(tree);
		return;
	}
	
	test_int = *(int*)BSTGetData(iter);
	expected_int = num;
	PrintTestCompare("TestBSTSingleElement - GetData", 1, &test_int, &expected_int, INT);
	
	PrintTestBoolean("TestBSTSingleElement - Element == Begin", 1, BSTIsSameIter(iter, BSTBegin(tree)));
	
	PrintTestBoolean("TestBSTSingleElement - Element == Prev(End)", 1, BSTIsSameIter(iter, BSTPrev(BSTEnd(tree))));
	
	PrintTestBoolean("TestBSTSingleElement - Next(Element) == End", 1, BSTIsSameIter(BSTNext(iter), BSTEnd(tree)));
	
	test_int = BSTIsEmpty(tree);
	expected_int = FALSE;
	PrintTestCompare("TestBSTSingleElement - IsEmpty", 1, &test_int, &expected_int, INT);
	
	test_size_t = BSTSize(tree);
	expected_size_t = 1;
	PrintTestCompare("TestBSTSingleElement - Size", 1, &test_size_t, &expected_size_t, SIZE_T);
	
	/*Remove*/
	
	test_int = *(int*)BSTRemove(iter);
	expected_int = num;
	PrintTestCompare("TestBSTSingleElement - BSTRemove return value", 1, &test_int, &expected_int, INT);
	
	test_int = BSTIsEmpty(tree);
	expected_int = TRUE;
	PrintTestCompare("TestBSTSingleElement - IsEmpty After Remove", 1, &test_int, &expected_int, INT);
	
	test_size_t = BSTSize(tree);
	expected_size_t = 0;
	PrintTestCompare("TestBSTSingleElement - Size After Remove", 1, &test_size_t, &expected_size_t, SIZE_T);
	
	BSTDestroy(tree);
}

static void HelperTestBSTNextBegin(size_t size)
{
	size_t i = 0;
	int expected_int = 0;
	int test_int = 0;
	size_t test_size_t = 0;
	size_t expected_size_t = 0;
	bst_iterator_t iter = {NULL};
	BST_t* tree = NULL;
	
	int* arr = (int*)malloc(size * sizeof(*arr));
	
	if (NULL == arr)
	{
		ALLOC_FAIL();
		return;
	}
	
	for (i = 0 ; i < size ; ++i)
	{
		arr[i] = size - 1 - i;
	}

	tree = BSTCreate(CmpIntParam);
	
	if (NULL == tree)
	{
		ALLOC_FAIL();
		free(arr);
		return;
	}
	
	for (i = 0 ; i < size ; ++i)
	{
		iter = BSTInsert(tree, arr + i);
		
		if (BSTIsSameIter(iter, BSTEnd(tree)))
		{
			ALLOC_FAIL();
			BSTDestroy(tree);
			free(arr);
			return;
		}
		
		test_int = *(int*)BSTGetData(BSTBegin(tree));
		expected_int = arr[i];
		PrintTestCompare("TestBSTNextBegin - GetData(Begin)", 1, &test_int, &expected_int, INT);
		
		test_size_t = BSTSize(tree);
		expected_size_t = i + 1;
		PrintTestCompare("TestBSTNextBegin - Size", 1, &test_size_t, &expected_size_t, SIZE_T);
	}
	
	BSTDestroy(tree);
	free(arr);
}

void TestBSTNextBegin()
{
	HelperTestBSTNextBegin(TOTAL_SIZE);
}

static void HelperTestBSTPrevEnd(size_t size)
{
	size_t i = 0;
	int expected_int = 0;
	int test_int = 0;
	bst_iterator_t iter = {NULL};
	BST_t* tree = NULL;
	
	int* arr = (int*)malloc(size * sizeof(*arr));
	
	if (NULL == arr)
	{
		ALLOC_FAIL();
		return;
	}
	
	CreateIntArray(arr, size);

	tree = BSTCreate(CmpIntParam);
	
	if (NULL == tree)
	{
		ALLOC_FAIL();
		free(arr);
		return;
	}
	
	for (i = 0 ; i < size ; ++i)
	{
		iter = BSTInsert(tree, arr + i);
		
		if (BSTIsSameIter(iter, BSTEnd(tree)))
		{
			ALLOC_FAIL();
			BSTDestroy(tree);
			free(arr);
			return;
		}
		
		test_int = *(int*)BSTGetData(BSTPrev(BSTEnd(tree)));
		expected_int = arr[i];
		PrintTestCompare("TestBSTPrevEnd - GetData(Prev(End))", 1, &test_int, &expected_int, INT);
	}
	
	BSTDestroy(tree);
	free(arr);
}

void TestBSTPrevEnd()
{
	HelperTestBSTPrevEnd(TOTAL_SIZE);
}

static void HelperTestBSTRandomInsertRemove(size_t size, size_t arr[], size_t remove_order[])
{
	static size_t inter_test_count = 0;
	size_t i = 0;
	int expected_int = 0;
	int test_int = 0;
	size_t test_size_t = 0;
	size_t expected_size_t = 0;
	bst_iterator_t iter = {NULL};
	
	BST_t* tree = BSTCreate(CmpIntParam);
	
	if (NULL == tree)
	{
		ALLOC_FAIL();
		return;
	}
	
	for (i = 0 ; i < size ; ++i)
	{
		iter = BSTInsert(tree, arr + i);
		
		if (BSTIsSameIter(iter, BSTEnd(tree)))
		{
			ALLOC_FAIL();
			BSTDestroy(tree);
			return;
		}
	}
	
	iter = BSTBegin(tree);
	
	for (i = 0 ; i < size ; ++i)
	{
		test_int = *(int*)BSTGetData(iter);
		expected_int = i;
		PrintTestCompare("TestBSTRandomInsertRemove - Next", inter_test_count * size + i, &test_int, &expected_int, INT);
		
		iter = BSTNext(iter);
	}
	
	iter = BSTEnd(tree);
	
	for (i = 0 ; i < size ; ++i)
	{
		iter = BSTPrev(iter);
	
		test_int = *(int*)BSTGetData(iter);
		expected_int = size - 1 - i;
		PrintTestCompare("TestBSTRandomInsertRemove - Prev", inter_test_count * size + i, &test_int, &expected_int, INT);
	}
	
	for (i = 0 ; i < size ; ++i)
	{
		iter = BSTFind(tree, arr + remove_order[i]);
		
		test_int = *(int*)BSTRemove(iter);
		expected_int = arr[remove_order[i]];
		PrintTestCompare("TestBSTRandomInsertRemove - BSTRemove return value", inter_test_count, &test_int, &expected_int, INT);
		
		test_size_t = BSTSize(tree);
		expected_size_t = size - 1 - i;
		PrintTestCompare("TestBSTRandomInsertRemove - Size After Remove", inter_test_count, &test_size_t, &expected_size_t, SIZE_T);
	}
	
	test_int = BSTIsEmpty(tree);
	expected_int = TRUE;
	PrintTestCompare("TestBSTRandomInsertRemove - IsEmpty After Removes", inter_test_count, &test_int, &expected_int, INT);
	
	BSTDestroy(tree);
	++inter_test_count;
}

static void TestBSTRandomInsertRemove()
{
	size_t i = 0;
	size_t j = 0;
	
	size_t** matrix = (size_t**)malloc(TOTAL_SIZE * sizeof(*matrix));
	
	if (NULL == matrix)
	{
		ALLOC_FAIL();
		return;
	}
	
	for (i = 0 ; i < TOTAL_SIZE ; ++i)
	{
		matrix[i] = (size_t*)malloc(TOTAL_SIZE * sizeof(size_t));
		
		if (NULL == matrix[i])
		{
			for (j = 0 ; j < i; ++j)
			{
				free(matrix[j]);
			}
			
			free(matrix);
		}
		
		CreatePermutation(matrix[i], TOTAL_SIZE);
	}
	
	for (i = 0 ; i < TOTAL_SIZE ; ++i)
	{
		for (j = 0 ; j < TOTAL_SIZE ; ++j)
		{
			HelperTestBSTRandomInsertRemove(TOTAL_SIZE, matrix[i], matrix[j]);
		}
	}
	
	for (i = 0 ; i < TOTAL_SIZE ; ++i)
	{
		free(matrix[i]);
	}
	
	free(matrix);
}

static void HelperTestBSTForEach(size_t size)
{
	size_t i = 0;
	int expected_int = 0;
	int test_int = 0;
	bst_iterator_t iter = {NULL};
	BST_t* tree = NULL;
	
	int* arr = (int*)malloc(size * sizeof(*arr));
	
	if (NULL == arr)
	{
		ALLOC_FAIL();
		return;
	}
	
	CreateIntArray(arr, size);

	tree = BSTCreate(CmpIntParam);
	
	if (NULL == tree)
	{
		ALLOC_FAIL();
		free(arr);
		return;
	}
	
	for (i = 0 ; i < size ; ++i)
	{
		iter = BSTInsert(tree, arr + i);
		
		if (BSTIsSameIter(iter, BSTEnd(tree)))
		{
			ALLOC_FAIL();
			BSTDestroy(tree);
			free(arr);
			return;
		}
		
		expected_int += arr[i];
	}
	
	BSTForEach(BSTBegin(tree), BSTEnd(tree), SumInts, &test_int);
	
	PrintTestCompare("TestBSTForEach", 1, &test_int, &expected_int, INT);
	
	test_int = 0;
	BSTForEach(BSTPrev(BSTEnd(tree)), BSTEnd(tree), SumInts, &test_int);
	
	expected_int = *(int*)BSTGetData(BSTPrev(BSTEnd(tree)));
	
	PrintTestCompare("TestBSTForEach - Single Node", 1, &test_int, &expected_int, INT);
	
	BSTDestroy(tree);
	free(arr);
}

static void TestBSTForEach()
{
	HelperTestBSTForEach(TOTAL_SIZE);
}

static void TestByFlag(char* flags)
{
	int i = 0;
	int test_amount = 0;
	
	Test_t tests[] = {
		TestBSTCreate,
		TestBSTSingleElement,
		TestBSTNextBegin,
		TestBSTPrevEnd,
		TestBSTRandomInsertRemove,
		TestBSTForEach
	};
	
	test_amount = ARR_SIZE(tests);
	
	if (verbose)
	{
		printf("\n\n ============TEST START============ \n\n");
	}
    
    while ('\0' != *flags && test_amount > i)
    {
    	if ('1' == *flags)
    	{
    		tests[i]();
    	}
    	++flags;
    	++i;
    }
    
    if (verbose)
	{
		printf("\n\n ============TEST END============ \n\n");
	}
}


int main(int argc, char* argv[])
{
	srand(0);
	
	printf("\n\n");

    if (argc == 1)
    {
        TestByFlag("1111111111111111111111111111");
    }

    /*We have an argument in argv[1] -
	we need to see whether verbose flag or test flags*/
    else if (argc == 2)
    {
		if (strcmp(argv[1], "-v") == 0)
		{
			verbose = 1;
			TestByFlag("1111111111111111111111111111");
		}
		else
		{
        	TestByFlag(argv[1]);
		}
    }

	/*Both verbose flag and test flags exist*/
	else
	{
		if (strcmp(argv[1], "-v") == 0)
        {
            verbose = 1;
        }
		TestByFlag(argv[2]);
	}

	if (total_tests == successful_tests)
	{
		printf("%d/%d - ALL TESTS SUCCESSFUL!\n", successful_tests, total_tests);
	}
	else
	{
		printf("%d/%d tests are successful\n", successful_tests, total_tests);
	}
	
	printf("\n\n");

    return (0);

}
