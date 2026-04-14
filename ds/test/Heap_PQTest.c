/***********************************************************************
File name: PQ_HeapTest.c
Author: Daniel Nekrassov
Reviewer: Chaya Teitelbaum
Date:2025-11-06
***********************************************************************/
#include <stdio.h> /*printf*/
#include <string.h> /*strcmp, memcmp*/
#include <stdlib.h> /*malloc, free, rand*/
#include <assert.h> /*assert*/

#include "Heap_PQ.h" /*testing functions*/

#define UNUSED(x) ((void)(x))
#define ARR_SIZE(arr) (sizeof(arr)/sizeof(arr[0]))

#define SUCCESS 0
#define FAILURE 1

#define TRUE 1
#define FALSE 0

#define RAND_INT 1000
#define RAND_CHAR 100
#define TOTAL_SIZE (size_t)10
#define SINGLE_SIZE (size_t)1
#define INVALID_PARAM -9999

#define ALLOC_FAIL() printf("ALLOCATION FAILED!\n")
		
#define TEST_STRING "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890abcdefghijklmnopqrstuvwxyz"

#define MIN2(a, b) ((a) < (b) ? (a) : (b))
static void PrintTestBoolean(char* test_name, int test_num, int boolean);
typedef void (*Test_t)();

typedef enum Type
{
	CHAR,
	UCHAR,
	INT,
	UINT,
	LONG,
	ULONG,
	SIZE_T,
	FLOAT,
	POINTER
}
type_t;

static int total_tests = 0;
static int successful_tests = 0;
static int verbose = 0;

static void PrintTestCompare(const char* test_name, int test_num, void* output, void* expected, type_t type);
static void CreateIntArray(int* arr, size_t size);


static int CmpIntParam(const void* data1, const void* data2)
{	
	assert(NULL != data1);
	assert(NULL != data2);
	
	return *(int*)data1 - *(int*)data2;
}

static int IsMatcherInt(const void* data1, void* data2)
{	
	assert(NULL != data1);
	assert(NULL != data2);
	
	return *(int*)data1 == *(int*)data2;
}

static void TestPQ_HeapCreate()
{
	int expected = 0;
	int test = 0;
	size_t test_size_t = 0;
	size_t expected_size_t = 0;

	pq_heap_t* queue = PQ_HeapCreate(CmpIntParam);

	if (NULL == queue)
	{
		ALLOC_FAIL();
		return;
	}
	
	test = PQ_HeapIsEmpty(queue);
	expected = 1;
	PrintTestCompare("PQ_HeapCreate - TestPQ_HeapIsEmpty", 1, &test, &expected, INT);
	
	test_size_t = PQ_HeapSize(queue);
	expected_size_t = 0;
	PrintTestCompare("PQ_HeapCreate - Size", 1, &test_size_t, &expected_size_t, SIZE_T);
	
	PQ_HeapDestroy(queue);
}


static void HelperTestPQ_HeapEnqueue(size_t size, int arr[], int expected[])
{
	static size_t inter_test_count = 1;
	size_t i = 0;
	size_t total_elements = 0;
	size_t expected_size_t = 0;
	size_t test_size_t = 0;
	int expected_int = 0;
	int test_int = 0;
	int status = SUCCESS;
	pq_heap_t* queue = NULL;
	
	assert(0 < size);
	assert(NULL != arr);
	assert(NULL != expected);

	queue = PQ_HeapCreate(CmpIntParam);

	if (NULL == queue)
	{
		ALLOC_FAIL();	
		return;
	}
	 
	for(i = 0; size > i; ++i)
	{
		status = PQ_HeapEnqueue(queue, &arr[i]);
		++total_elements;
		
		if (SUCCESS != status)
		{
			ALLOC_FAIL();
			PQ_HeapDestroy(queue);
			return;
		}
		
		test_int = *(int*)PQ_HeapPeek(queue);
		expected_int = expected[i];
		PrintTestCompare("TestPQ_HeapEnqueue - TestPQ_HeapPeek", inter_test_count, &test_int, &expected_int, INT);
	}
	
	test_size_t = PQ_HeapSize(queue);
	expected_size_t = total_elements;
	PrintTestCompare("TestPQ_HeapEnqueue - Size", inter_test_count, &test_size_t, &expected_size_t, SIZE_T);
	
	test_int = PQ_HeapIsEmpty(queue);
	expected_int = 0;
	PrintTestCompare("TestPQ_HeapEnqueue - TestPQ_HeapIsNotEmpty", inter_test_count, &test_int, &expected_int, INT);
	
	PQ_HeapDestroy(queue);
	++inter_test_count;
}


static void TestPQ_HeapEnqueue()
{
	size_t i = 0;
	int single[] = {17};
	int arr_total_matrix[][TOTAL_SIZE] = {{0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
										  {5, 6, 7, 8, 9, 4, 2, 0, 1, 3},
										  {9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
										  {0, 1, 2, 3, 4, 0, 1, 2, 3, 4},
										  {7, 7, 7, 7, 7, 7, 7, 7, 7, 7},
										  {7, 7, 7, 7, 7, 9, 7, 7, 7, 7}};
										  
	/*expected is PQ_HeapPeek() by order of insertion*/
	int expected_total_matrix[][TOTAL_SIZE] = {{0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
											   {5, 6, 7, 8, 9, 9, 9, 9, 9, 9},
											   {9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
											   {0, 1, 2, 3, 4, 4, 4, 4, 4, 4},
											   {7, 7, 7, 7, 7, 7, 7, 7, 7, 7},
											   {7, 7, 7, 7, 7, 9, 9, 9, 9, 9}};

	HelperTestPQ_HeapEnqueue(SINGLE_SIZE, single, single);
	
	for(i = 0; i < ARR_SIZE(expected_total_matrix); ++i)
	{
		HelperTestPQ_HeapEnqueue(TOTAL_SIZE, arr_total_matrix[i], expected_total_matrix[i]);
	}
}

static void HelperTestPQ_HeapDequeue(size_t size, int arr[], int expected[])
{
	static size_t inter_test_count = 1;
	size_t i = 0;
	size_t expected_size_t = 0;
	size_t test_size_t = 0;
	int expected_int = 0;
	int test_int = 0;
	int status = SUCCESS;
	pq_heap_t* queue = NULL;
	
	assert(0 < size);
	assert(NULL != arr);
	assert(NULL != expected);

	queue = PQ_HeapCreate(CmpIntParam);

	if (NULL == queue)
	{
		ALLOC_FAIL();	
		return;
	}
	
	for(i = 0; size > i; ++i)
	{
		status = PQ_HeapEnqueue(queue, &arr[i]);
		
		if (SUCCESS != status)
		{
			ALLOC_FAIL();
			PQ_HeapDestroy(queue);
			return;
		}
	}
	
	for(i = 0; size > i; ++i)
	{
		test_int = *(int*)PQ_HeapDequeue(queue);
		expected_int = expected[i];
		PrintTestCompare("TestPQ_HeapDequeue - PQ_HeapPeek", inter_test_count, &test_int, &expected_int, INT);
	}
	
	test_size_t = PQ_HeapSize(queue);
	expected_size_t = 0;
	PrintTestCompare("TestPQ_HeapDequeue - Size", inter_test_count, &test_size_t, &expected_size_t, SIZE_T);
	
	test_int = PQ_HeapIsEmpty(queue);
	expected_int = 1;
	PrintTestCompare("TestPQ_HeapDequeue - TestPQ_HeapIsNotEmpty", inter_test_count, &test_int, &expected_int, INT);
	
	PQ_HeapDestroy(queue);
	++inter_test_count;
}

static void TestPQ_HeapDequeue()
{
	size_t i = 0;
	int single[] = {17};
	int arr_total_matrix[][TOTAL_SIZE] = {{0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
										  {5, 6, 7, 8, 9, 4, 2, 0, 1, 3},
										  {9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
										  {0, 1, 2, 3, 4, 0, 1, 2, 3, 4},
										  {7, 7, 7, 7, 7, 7, 7, 7, 7, 7},
										  {7, 7, 7, 7, 7, 5, 7, 7, 7, 7}};
										  
	/*expected is PQ_HeapPeek() by order of dequeue*/
	int expected_total_matrix[][TOTAL_SIZE] = {{9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
											   {9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
											   {9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
											   {4, 4, 3, 3, 2, 2, 1, 1, 0, 0},
											   {7, 7, 7, 7, 7, 7, 7, 7, 7, 7},
											   {7, 7, 7, 7, 7, 7, 7, 7, 7, 5}};

	HelperTestPQ_HeapDequeue(SINGLE_SIZE, single, single);
	
	for(i = 0; i < ARR_SIZE(expected_total_matrix); ++i)
	{
		HelperTestPQ_HeapDequeue(TOTAL_SIZE, arr_total_matrix[i], expected_total_matrix[i]);
	}
}

static void HelperTestPQ_HeapClear(size_t size)
{
	static size_t inter_test_count = 1;
	size_t i = 0;
	size_t expected_size_t = 0;
	size_t test_size_t = 0;
	int expected_int = 0;
	int test_int = 0;
	int status = SUCCESS;
	int* arr = NULL;
	pq_heap_t* queue = NULL;
	
	assert(0 < size);
	
	arr = malloc(size*sizeof(*arr));
	
	if (NULL == arr)
	{
		ALLOC_FAIL();	
		return;
	}

	queue = PQ_HeapCreate(CmpIntParam);

	if (NULL == queue)
	{
		ALLOC_FAIL();
		free(arr);	
		return;
	}
	
	CreateIntArray(arr, size);
	
	for(i = 0; size > i; ++i)
	{
		status = PQ_HeapEnqueue(queue, &arr[i]);
		
		if (SUCCESS != status)
		{
			ALLOC_FAIL();
			PQ_HeapDestroy(queue);
			free(arr);
			return;
		}
	}
	
	PQ_HeapClear(queue);
	
	test_size_t = PQ_HeapSize(queue);
	expected_size_t = 0;
	PrintTestCompare("TestPQ_HeapDequeue - Size", inter_test_count, &test_size_t, &expected_size_t, SIZE_T);
	
	test_int = PQ_HeapIsEmpty(queue);
	expected_int = 1;
	PrintTestCompare("TestPQ_HeapDequeue - TestPQ_HeapIsNotEmpty", inter_test_count, &test_int, &expected_int, INT);
	
	PQ_HeapDestroy(queue);
	free(arr);
	++inter_test_count;
}

static void HelperTestPQ_HeapClearEmptyQueue()
{
	static size_t inter_test_count = 1;
	size_t expected_size_t = 0;
	size_t test_size_t = 0;
	int expected_int = 0;
	int test_int = 0;
	pq_heap_t* queue = NULL;

	queue = PQ_HeapCreate(CmpIntParam);

	if (NULL == queue)
	{
		ALLOC_FAIL();
		return;
	}
	
	PQ_HeapClear(queue);
	
	test_size_t = PQ_HeapSize(queue);
	expected_size_t = 0;
	PrintTestCompare("TestPQ_HeapDequeue - Size", inter_test_count, &test_size_t, &expected_size_t, SIZE_T);
	
	test_int = PQ_HeapIsEmpty(queue);
	expected_int = 1;
	PrintTestCompare("TestPQ_HeapDequeue - TestPQ_HeapIsNotEmpty", inter_test_count, &test_int, &expected_int, INT);
	
	PQ_HeapDestroy(queue);
	++inter_test_count;
}

static void TestPQ_HeapClear()
{
	HelperTestPQ_HeapClearEmptyQueue();
	HelperTestPQ_HeapClear(SINGLE_SIZE);
	HelperTestPQ_HeapClear(TOTAL_SIZE);
}

static void HelperTestPQ_HeapErase(size_t size, int arr[], int erase_idx[], int expected[])
{
	static size_t inter_test_count = 1;
	size_t i = 0;
	
	size_t expected_size_t = 0;
	size_t test_size_t = 0;
	int expected_int = 0;
	int test_int = 0;
	void* expected_ptr = NULL;
	void* test_ptr = NULL;
	
	int status = SUCCESS;
	int invalid_param = INVALID_PARAM;
	
	pq_heap_t* queue = NULL;
	
	assert(0 < size);
	assert(NULL != arr);
	assert(NULL != erase_idx);
	assert(NULL != expected);

	queue = PQ_HeapCreate(CmpIntParam);

	if (NULL == queue)
	{
		ALLOC_FAIL();	
		return;
	}
	
	for(i = 0; size > i; ++i)
	{
		status = PQ_HeapEnqueue(queue, &arr[i]);
		
		if (SUCCESS != status)
		{
			ALLOC_FAIL();
			PQ_HeapDestroy(queue);
			return;
		}
	}
	
	test_ptr = PQ_HeapErase(queue, IsMatcherInt, &invalid_param);
	expected_ptr = NULL;
	PrintTestCompare("TestPQ_HeapErase - PQ_HeapErase with Invalid Param", inter_test_count, &test_ptr, &expected_ptr, POINTER);
	
	for(i = 0; size > i; ++i)
	{
		test_int = *(int*)PQ_HeapPeek(queue);
		expected_int = expected[i];
		PrintTestCompare("TestPQ_HeapErase - PQ_HeapPeek", inter_test_count, &test_int, &expected_int, INT);
	
		test_int = *(int*)PQ_HeapErase(queue, IsMatcherInt, (arr + erase_idx[i]));
		expected_int = *(arr + erase_idx[i]);
		PrintTestCompare("TestPQ_HeapErase - PQ_HeapErase with Valid Param", inter_test_count, &test_int, &expected_int, INT);
	}
	
	test_size_t = PQ_HeapSize(queue);
	expected_size_t = 0;
	PrintTestCompare("TestPQ_HeapDequeue - Size", inter_test_count, &test_size_t, &expected_size_t, SIZE_T);
	
	test_int = PQ_HeapIsEmpty(queue);
	expected_int = 1;
	PrintTestCompare("TestPQ_HeapDequeue - TestPQ_HeapIsNotEmpty", inter_test_count, &test_int, &expected_int, INT);
	
	PQ_HeapDestroy(queue);
	++inter_test_count;
}

static void TestPQ_HeapErase()
{
	size_t i = 0;
	int single[] = {17};
	int single_erase_idx[] = {0};
	int arr_total_matrix[][TOTAL_SIZE] = {{0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
										  {0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
										  {0, 1, 2, 3, 4, 0, 1, 2, 3, 4},
										  {7, 7, 7, 7, 7, 7, 7, 7, 7, 7}};
	
	/*needs to be a permutation of [0, TOTAL_SIZE-1]*/							  
	int erase_idx_matrix[][TOTAL_SIZE] = {{9, 6, 8, 1, 7, 4, 5, 2, 3, 0},
										  {9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
										  {9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
										  {5, 1, 9, 7, 4, 0, 8, 3, 6, 2}};
										  
	/*expected is PQ_HeapPeek() by order of dequeue*/
	int expected_total_matrix[][TOTAL_SIZE] = {{9, 8, 8, 7, 7, 5, 5, 3, 3, 0},
											   {9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
											   {4, 4, 4, 4, 4, 4, 3, 2, 1, 0},
											   {7, 7, 7, 7, 7, 7, 7, 7, 7, 7}};

	HelperTestPQ_HeapErase(SINGLE_SIZE, single, single_erase_idx, single);
	
	for(i = 0; i < ARR_SIZE(expected_total_matrix); ++i)
	{
		HelperTestPQ_HeapErase(TOTAL_SIZE, arr_total_matrix[i], erase_idx_matrix[i], expected_total_matrix[i]);
	}
}

static void TestByFlag(char* flags)
{
	int i = 0;
	int test_amount = 0;
	Test_t tests[] = {
	TestPQ_HeapCreate,
	TestPQ_HeapEnqueue,
	TestPQ_HeapDequeue,
	TestPQ_HeapClear,
	TestPQ_HeapErase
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
	
	UNUSED(PrintTestBoolean);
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

static size_t GetTypeSize(type_t type)
{
    switch (type)
    {
        case CHAR:
        {
        	return sizeof(char);
        }
        case UCHAR:
        {
        	return sizeof(unsigned char);
        }
        case INT:
        {
        	return sizeof(int);
        }
        case UINT:
        {
        	return sizeof(unsigned int);
        }
        case LONG:
        {
        	return sizeof(long);
        }
        case ULONG:
        {
        	return sizeof(unsigned long);
        }
        case SIZE_T:
        {
        	return sizeof(size_t);
        }
        case POINTER:
        {
        	return sizeof(void*);
        }
        case FLOAT:
        {
        	return sizeof(float);
        }
        default:
        {
        	return 0;
    	}
    }
}

static void PrintValue(void *value, type_t type)
{
    switch (type)
    {
        case CHAR:    
        {
        	printf("%c", *(char *)value); 
        	break;
        }
        case UCHAR:    
        {
        	printf("%x", *(unsigned char *)value); 
        	break;
        }
        case INT:    
        {
        	printf("%d", *(int *)value); 
        	break;
        }
        case UINT:    
        {
        	printf("%u", *(unsigned int *)value); 
        	break;
        }
        case LONG:    
        {
        	printf("%ld", *(long *)value); 
        	break;
        }
        case ULONG:    
        {
        	printf("%lu", *(unsigned long *)value); 
        	break;
        }
        case SIZE_T:    
        {
        	printf("%lu", *(size_t *)value); 
        	break;
        }
        case POINTER:    
        {
        	printf("%p", value); 
        	break;
        }
        case FLOAT:    
        {
        	printf("%f", *(float *)value); 
        	break;
        }
        default:      
        {
        	printf("<?>"); 
        	break;
        }
    }
}

static void PrintTestCompare(const char* test_name, int test_num, void* output, void* expected, type_t type)
{
    size_t nbytes = GetTypeSize(type);

    ++total_tests;

    if (0 == memcmp(output, expected, nbytes))
    {
        ++successful_tests;
        if (verbose)
        {
            printf("Test name: %s %d - Test Success: Expected And Received (", test_name, test_num);
		    PrintValue(expected, type);
		    printf(")\n");
        }
    }
    else
    {
        printf("Test name: %s %d - Test Failed: Expected (", test_name, test_num);
        PrintValue(expected, type);
        printf("), Received (");
        PrintValue(output, type);
        printf(")\n");
    }
}

static void PrintTestBoolean(char* test_name, int test_num, int boolean)
{
    ++total_tests;
    if (boolean)
    {
        ++successful_tests;
        if(verbose)
        {
            printf("Test name: %s %d - Test Success\n", test_name, test_num);
        }
    }
    else
    {
        printf("Test name: %s %d- Test Failed\n", test_name, test_num);
    }
}

static void CreateIntArray(int* arr, size_t size)
{
	size_t i = 0;
	for(i = 0 ; size > i; ++i)
	{
		*arr = (int) i;
		++arr;
	}
}
