/***********************************************************************
File name: SortedListTest.c
Author: Daniel Nekrassov
Reviewer:
Date:2025-10-28
***********************************************************************/
#include <stdio.h> /*printf*/
#include <string.h> /*strcmp, memcmp*/
#include <stdlib.h> /*malloc, free, rand*/
#include <assert.h> /*assert*/

#include "SortedList.h" /*testing functions*/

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

#define ALLOC_FAIL() printf("ALLOCATION FAILED!\n")
		
#define TEST_STRING "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890abcdefghijklmnopqrstuvwxyz"

#define MIN2(a, b) ((a) < (b) ? (a) : (b))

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

static void PrintTestCompare(const char *test_name, int test_num, void *output, void *expected, type_t type);
static void PrintTestBoolean(char* test_name, int test_num, int boolean);
static void CreateIntArray(int* arr, size_t size);

static sort_iterator_t MultiNext(sort_iterator_t curr, size_t n)
{
	while(0 < n--)
	{
		curr = SortedListNext(curr);
	}
	
	return curr;
}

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

static int SumInts(const void* data, void* param)
{
	*(int*)param += *(int*)data;
	return SUCCESS;
}

static void TestSortedListCreate()
{
	int expected = 0;
	int test = 0;
	size_t test_size_t = 0;
	size_t expected_size_t = 0;

	sort_list_t* list = SortedListCreate(CmpIntParam);

	if (NULL == list)
	{
		ALLOC_FAIL();
		return;
	}
	
	test = SortedListIsEmpty(list);
	expected = 1;
	PrintTestCompare("TestSortedListCreate - TestSortedListIsEmpty", 1, &test, &expected, INT);
	
	test = SortedListIsEqual(SortedListEnd(list), SortedListBegin(list));
	PrintTestBoolean("TestSortedListCreate - Begin == End when empty", 1, test);
	
	test_size_t = SortedListSize(list);
	expected_size_t = 0;
	PrintTestCompare("TestSortedListCreate - Size", 1, &test_size_t, &expected_size_t, SIZE_T);
	
	SortedListDestroy(list);
}


static void HelperTestSortedListInsert(size_t size, int arr[], int expected[])
{
	static size_t inter_test_count = 1;
	size_t i = 0;
	size_t total_elements = 0;
	size_t expected_size_t = 0;
	size_t test_size_t = 0;
	int expected_int = 0;
	int test_int = 0;
	sort_list_t* list = NULL;
	sort_iterator_t iter = {NULL};
	
	assert(0 < size);
	assert(NULL != arr);
	assert(NULL != expected);

	list = SortedListCreate(CmpIntParam);

	if (NULL == list)
	{
		ALLOC_FAIL();	
		return;
	}
	
	for(i = 0; size > i; ++i)
	{
		iter = SortedListInsert(list, &arr[i]);
		++total_elements;
		
		if (SortedListIsEqual(iter, SortedListEnd(list)))
		{
			ALLOC_FAIL();
			SortedListDestroy(list);
			return;
		}
		
		test_int = *(int*)SortedListGetData(iter);
		expected_int = arr[i];
		PrintTestCompare("TestSortedListInsert - TestSortedListInsert", inter_test_count, &test_int, &expected_int, INT);
	}
	
	test_size_t = SortedListSize(list);
	expected_size_t = total_elements;
	PrintTestCompare("TestSortedListInsert - Size", inter_test_count, &test_size_t, &expected_size_t, SIZE_T);
	
	test_int = SortedListIsEmpty(list);
	expected_int = 0;
	PrintTestCompare("TestSortedListInsert - TestSortedListIsNotEmpty", inter_test_count, &test_int, &expected_int, INT);
	
	iter = SortedListBegin(list);
	
	for(i = 0; size > i; ++i)
	{
		test_int = *(int*)SortedListGetData(iter);
		expected_int = expected[i];
		PrintTestCompare("TestSortedListInsert - Test Sorted", inter_test_count, &test_int, &expected_int, INT);
		
		iter = SortedListNext(iter);
	}
	
	SortedListDestroy(list);
	++inter_test_count;
}

static void HelperTestSortedListPops(size_t size, int arr[], int expected[])
{
	static size_t inter_test_count = 1;
	size_t i = 0;
	int expected_int[3] = {0, 0, 0};
	int test_int[3] = {0, 0, 0};
	
	sort_list_t* list = NULL;
	sort_iterator_t iter = {NULL};
	
	assert(0 < size);
	assert(NULL != arr);
	assert(NULL != expected);

	list = SortedListCreate(CmpIntParam);

	if (NULL == list)
	{
		ALLOC_FAIL();	
		return;
	}
	
	for(i = 0; size > i; ++i)
	{
		iter = SortedListInsert(list, &arr[i]);
		
		if (SortedListIsEqual(iter, SortedListEnd(list)))
		{
			ALLOC_FAIL();
			SortedListDestroy(list);
			return;
		}
	}
	
	test_int[0] = *(int*)SortedListPopFront(list);
	expected_int[0] = expected[0];
	PrintTestCompare("TestSortedListPops - PopFront", inter_test_count, &test_int[0], &expected_int[0], INT);
	
	iter = SortedListInsert(list, &expected_int[0]);
		
	if (SortedListIsEqual(iter, SortedListEnd(list)))
	{
		ALLOC_FAIL();
		SortedListDestroy(list);
		return;
	}
	
	test_int[1] = *(int*)SortedListPopBack(list);
	expected_int[1] = expected[size-1];
	PrintTestCompare("TestSortedListPops - PopBack", inter_test_count, &test_int[1], &expected_int[1], INT);
	
	iter = SortedListInsert(list, &expected_int[1]);
	if (SortedListIsEqual(iter, SortedListEnd(list)))
	{
		ALLOC_FAIL();
		SortedListDestroy(list);
		return;
	}
	
	iter = MultiNext(SortedListBegin(list), size/2);
	test_int[2] = *(int*)SortedListGetData(iter);
	expected_int[2] = expected[size/2];
	iter = SortedListRemoveAt(iter);
	PrintTestCompare("TestSortedListPops - RemoveAt", inter_test_count, &test_int[2], &expected_int[2], INT);
	PrintTestBoolean("TestSortedListPops - RemoveAt Return", inter_test_count, SortedListIsEqual(iter, MultiNext(SortedListBegin(list), size/2)));
	
	SortedListDestroy(list);
	++inter_test_count;
}

static void TestSortedListModifications()
{
	size_t i = 0;
	int single[] = {17};
	int arr_total_matrix[][TOTAL_SIZE] = {{0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
										  {5, 6, 7, 8, 9, 0, 1, 2, 3, 4},
										  {9, 8, 7, 6, 5, 4, 3, 2, 1, 0},
										  {0, 1, 2, 3, 4, 0, 1, 2, 3, 4},
										  {7, 7, 7, 7, 7, 7, 7, 7, 7, 7},
										  {7, 7, 7, 7, 7, 5, 7, 7, 7, 7}};
	int expected_total_matrix[][TOTAL_SIZE] = {{0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
											   {0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
											   {0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
											   {0, 0, 1, 1, 2, 2, 3, 3, 4, 4},
											   {7, 7, 7, 7, 7, 7, 7, 7, 7, 7},
											   {5, 7, 7, 7, 7, 7, 7, 7, 7, 7}};

	HelperTestSortedListInsert(SINGLE_SIZE, single, single);
	HelperTestSortedListPops(SINGLE_SIZE, single, single);
	
	for(i = 0; i < ARR_SIZE(expected_total_matrix); ++i)
	{
		HelperTestSortedListInsert(TOTAL_SIZE, arr_total_matrix[i], expected_total_matrix[i]);
		HelperTestSortedListPops(TOTAL_SIZE, arr_total_matrix[i], expected_total_matrix[i]);
	}
}


static void HelperTestSortedListForEach(size_t size)
{
	static size_t inter_test_count = 1;
	size_t i = 0;
	int* arr = NULL;
	sort_list_t* list = NULL;
	int expected = 0;
	int test = 0;
	sort_iterator_t iter = {NULL};
	
	assert(0 < size);
	
	arr = (int*) malloc(size * sizeof(*arr));
	
	if (NULL == arr)
	{
		ALLOC_FAIL();
		return;
	}

	list = SortedListCreate(CmpIntParam);

	if (NULL == list)
	{
		ALLOC_FAIL();
		free(arr);
		return;
	}
	
	CreateIntArray(arr, size);
	
	for(i = 0; size > i; ++i)
	{
		expected += arr[i];
		iter = SortedListInsert(list, arr + i);
		
		if (SortedListIsEqual(iter, SortedListEnd(list)))
		{
			ALLOC_FAIL();
			SortedListDestroy(list);
			free(arr);
			return;
		}
	}
	
	SortedListForEach(SortedListBegin(list), SortedListEnd(list), &SumInts, &test);
	PrintTestCompare("TestSortedListForEach", inter_test_count, &test, &expected, INT);
	
	SortedListDestroy(list);
	free(arr);
	++inter_test_count;
}

static void TestSortedListForEach()
{
	HelperTestSortedListForEach(SINGLE_SIZE);
	HelperTestSortedListForEach(2);
	HelperTestSortedListForEach(TOTAL_SIZE);
}


static void HelperTestSortedListFind(size_t size)
{
	static size_t inter_test_count = 1;
	size_t i = 0;
	int* arr = NULL;
	sort_list_t* list = NULL;
	sort_iterator_t expected = {NULL};
	sort_iterator_t test = {NULL};
	sort_iterator_t iter = {NULL};
	
	assert(0 < size);
	
	arr = (int*) malloc(size * sizeof(*arr));
	
	if (NULL == arr)
	{
		ALLOC_FAIL();
		return;
	}

	list = SortedListCreate(CmpIntParam);

	if (NULL == list)
	{
		ALLOC_FAIL();
		free(arr);
		return;
	}
	
	CreateIntArray(arr, size);
	
	for (i = 0; size > i; ++i)
	{
		iter = SortedListInsert(list, arr + i);
		
		if (SortedListIsEqual(iter, SortedListEnd(list)))
		{
			ALLOC_FAIL();
			SortedListDestroy(list);
			free(arr);
			return;
		}
	}
	
	iter = SortedListBegin(list);
	
	for (i = 0 ; size > i; ++i)
	{
		test = SortedListFind(list, SortedListBegin(list), SortedListEnd(list), &i);
		expected = iter;
		PrintTestBoolean("TestSortedListFind", inter_test_count, SortedListIsEqual(test, expected));
		
		test = SortedListFindIf(SortedListBegin(list), SortedListEnd(list), &IsMatcherInt ,&i);
		PrintTestBoolean("TestSortedListFindIf", inter_test_count, SortedListIsEqual(test, expected));
		
		iter = SortedListNext(iter);
	}
	
	i = size + 1;
	test = SortedListFind(list, SortedListBegin(list), SortedListEnd(list), &i);
	expected = SortedListEnd(list);
	PrintTestBoolean("TestSortedListFind - Case Not Found", inter_test_count, SortedListIsEqual(test, expected));
	
	test = SortedListFindIf(SortedListBegin(list), SortedListEnd(list), &IsMatcherInt ,&i);
	PrintTestBoolean("TestSortedListFindIf - Case Not Found", inter_test_count, SortedListIsEqual(test, expected));
	
	SortedListDestroy(list);
	free(arr);
	++inter_test_count;
}

static void TestSortedListFind()
{
	HelperTestSortedListFind(SINGLE_SIZE);
	HelperTestSortedListFind(2);
	HelperTestSortedListFind(TOTAL_SIZE);
}

static void HelperTestSortedListsMerge(int* arr1, int* arr2, int* expected, size_t size1, size_t size2, size_t size_expected)
{
	static size_t inter_test_count = 1;
	size_t i = 0;
	int expected_int = 0;
	int test_int = 0;
	size_t expected_size_t = 0;
	size_t test_size_t = 0;
	sort_list_t* list1 = NULL;
	sort_list_t* list2 = NULL;
	sort_iterator_t iter = {NULL};
	
	assert(size1 + size2 == size_expected);

	list1 = SortedListCreate(CmpIntParam);

	if (NULL == list1)
	{
		ALLOC_FAIL();	
		return;
	}
	
	list2 = SortedListCreate(CmpIntParam);
	
	if (NULL == list2)
	{
		ALLOC_FAIL();
		SortedListDestroy(list1);
		return;
	}
	
	for(i = 0; size1 > i; ++i)
	{
		iter = SortedListInsert(list1, &arr1[i]);
		
		if (SortedListIsEqual(iter, SortedListEnd(list1)))
		{
			ALLOC_FAIL();
			SortedListDestroy(list1);
			SortedListDestroy(list2);
			return;
		}
	}
	
	for(i = 0; size2 > i; ++i)
	{
		iter = SortedListInsert(list2, &arr2[i]);
		
		if (SortedListIsEqual(iter, SortedListEnd(list2)))
		{
			ALLOC_FAIL();
			SortedListDestroy(list1);
			SortedListDestroy(list2);
			return;
		}
	}
	
	SortedListsMerge(list1, list2);
	
	test_int = SortedListIsEmpty(list2);
	expected_int = 1;
	PrintTestCompare("TestSortedListsMerge - Testing list2 is empty after merge", inter_test_count, &test_int, &expected_int, INT);
	
	test_size_t = SortedListSize(list1);
	expected_size_t = size_expected;
	PrintTestCompare("TestSortedListsMerge - Testing list1 size after merge", inter_test_count, &test_size_t, &expected_size_t, SIZE_T);
	
	iter = SortedListBegin(list1);
	
	for(i = 0; size_expected > i; ++i)
	{
		test_int = *(int*)SortedListGetData(iter);
		expected_int = expected[i];
		PrintTestCompare("TestSortedListsMerge - Comparison", inter_test_count, &test_int, &expected_int, INT);
		
		iter = SortedListNext(iter);
	}
	
	SortedListDestroy(list1);
	SortedListDestroy(list2);
	++inter_test_count;
}

static void TestSortedListsMerge()
{
	int arr1_A[] = {0, 2, 3, 1};
	int arr2_A[] = {5, 6, 4};
	int expected_A[] = {0, 1, 2, 3, 4, 5, 6};
	int arr1_A_sorted[] = {0, 1, 2, 3};
	
	int arr1_B[] = {0, 2, 4, 6};
	int arr2_B[] = {1, 3, 5};
	int expected_B[] = {0, 1, 2, 3, 4, 5, 6};
	
	int arr1_C[] = {0, 6};
	int arr2_C[] = {1, 2, 3, 4, 5};
	int expected_C[] = {0, 1, 2, 3, 4, 5, 6};
	
	int arr1_D[] = {7, 7};
	int arr2_D[] = {7, 7, 7, 7, 7};
	int expected_D[] = {7, 7, 7, 7, 7, 7, 7};
	
	int arr1_E[] = {7};
	int arr2_E[] = {7, 7, 7, 7, 5, 7};
	int expected_E[] = {5, 7, 7, 7, 7, 7, 7};
	
	HelperTestSortedListsMerge(NULL, NULL, NULL, 0, 0, 0);
	
	HelperTestSortedListsMerge(arr1_A, arr2_A, expected_A, ARR_SIZE(arr1_A), ARR_SIZE(arr2_A), ARR_SIZE(expected_A));
	HelperTestSortedListsMerge(arr2_A, arr1_A, expected_A, ARR_SIZE(arr2_A), ARR_SIZE(arr1_A), ARR_SIZE(expected_A));
	
	HelperTestSortedListsMerge(arr1_A, NULL, arr1_A_sorted, ARR_SIZE(arr1_A), 0, ARR_SIZE(arr1_A_sorted));
	HelperTestSortedListsMerge(NULL, arr1_A, arr1_A_sorted, 0, ARR_SIZE(arr1_A), ARR_SIZE(arr1_A_sorted));
	
	HelperTestSortedListsMerge(arr1_B, arr2_B, expected_B, ARR_SIZE(arr1_B), ARR_SIZE(arr2_B), ARR_SIZE(expected_B));
	HelperTestSortedListsMerge(arr2_B, arr1_B, expected_B, ARR_SIZE(arr2_B), ARR_SIZE(arr1_B), ARR_SIZE(expected_B));
	
	HelperTestSortedListsMerge(arr1_C, arr2_C, expected_C, ARR_SIZE(arr1_C), ARR_SIZE(arr2_C), ARR_SIZE(expected_C));
	HelperTestSortedListsMerge(arr2_C, arr1_C, expected_C, ARR_SIZE(arr2_C), ARR_SIZE(arr1_C), ARR_SIZE(expected_C));

	HelperTestSortedListsMerge(arr1_D, arr2_D, expected_D, ARR_SIZE(arr1_D), ARR_SIZE(arr2_D), ARR_SIZE(expected_D));
	HelperTestSortedListsMerge(arr2_D, arr1_D, expected_D, ARR_SIZE(arr2_D), ARR_SIZE(arr1_D), ARR_SIZE(expected_D));

	HelperTestSortedListsMerge(arr1_D, NULL, arr1_D, ARR_SIZE(arr1_D), 0, ARR_SIZE(arr1_D));
	HelperTestSortedListsMerge(NULL, arr1_D, arr1_D, 0, ARR_SIZE(arr1_D), ARR_SIZE(arr1_D));
	
	HelperTestSortedListsMerge(arr1_E, arr2_E, expected_E, ARR_SIZE(arr1_E), ARR_SIZE(arr2_E), ARR_SIZE(expected_E));
	HelperTestSortedListsMerge(arr2_E, arr1_E, expected_E, ARR_SIZE(arr2_E), ARR_SIZE(arr1_E), ARR_SIZE(expected_E));
}

static void TestByFlag(char* flags)
{
	int i = 0;
	int test_amount = 0;
	Test_t tests[] = {
	TestSortedListCreate,
	TestSortedListModifications,
	TestSortedListForEach,
	TestSortedListFind,
	TestSortedListsMerge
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

static void PrintTestCompare(const char *test_name, int test_num, void *output, void *expected, type_t type)
{
    size_t nbytes = GetTypeSize(type);

    ++total_tests;

    if (0 == memcmp(output, expected, nbytes))
    {
        ++successful_tests;
        if (verbose)
        {
            printf("Test name: %s %d - Test Success\n", test_name, test_num);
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

