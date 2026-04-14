#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */
#include <stdlib.h> /* malloc */
#include <time.h>
#include "Heap.h"

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"
#define RAND_ARRAY_SIZE 500
#define TOTAL_NODES 20
#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))

static void Swap(int* arr, size_t a, size_t b);
static void HeapifyDown(int* arr, int index, size_t size);
static void Floyd(int* arr, size_t size);
static int QSCompare(const void* a, const void* b);

static void HeapSort(int* arr, size_t size);

static void TestHeapSortInt();


static int IntCmp(const void* data1, const void* data2)
{
    return *(int*)data1 - *(int*)data2;
}

static int IsMatch(const void* data, void* param)
{
    return *(int*)data == *(int*)param;
}

static void TestHeapCreate(void)
{
    heap_t* heap = NULL;
    size_t failed = 0;
    
    TEST_START(HeapCreate);
    
    heap = HeapCreate(IntCmp);
    if (NULL == heap)
    {
        ++failed;
    }
    
    HeapDestroy(heap);
    
    TEST_RESULT(HeapCreate, failed);
}

static void TestHeapInsertAndPeek(void)
{
    heap_t* heap = NULL;
    size_t failed = 0;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 10};
    size_t i = 0;
    int* peek_val = NULL;
    
    TEST_START(HeapInsertAndPeek);
    
    heap = HeapCreate(IntCmp);
    
    if (NULL != HeapPeek(heap))
    {
        ++failed;
    }
    

    for (i = 0; i < 8; ++i)
    {
        if (0 != HeapInsert(heap, &values[i]))
        {
            ++failed;
        }
    }
    
    if (8 != HeapSize(heap))
    {
        ++failed;
    }
    
    peek_val = (int*)HeapPeek(heap);
    if (NULL == peek_val)
    {
        ++failed;
    }
    else if (80 != *peek_val)
    {
        ++failed;
    }
    
    HeapDestroy(heap);
    
    TEST_RESULT(HeapInsertAndPeek, failed);
}

static void TestHeapPop(void)
{
    heap_t* heap = NULL;
    size_t failed = 0;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 10};
    int expected[] = {80, 70, 60, 50, 40, 30, 20, 10};
    size_t i = 0;
    int* pop_val = NULL;
    
    TEST_START(HeapPop);
    
    heap = HeapCreate(IntCmp);

    for (i = 0; i < 8; ++i)
    {
        HeapInsert(heap, &values[i]);
        
    }
    
    for (i = 0; i < 8; ++i)
    {
        pop_val = (int*)HeapPop(heap);
        if (NULL == pop_val)
        {
            ++failed;
        }
        else 
        {
            if (expected[i] != *pop_val)
            {
                ++failed;
            }
    }
    }
    
    if (!HeapIsEmpty(heap))
    {
        ++failed;
    }
    
    if (NULL != HeapPop(heap))
    {
        ++failed;
    }
    
    HeapDestroy(heap);
    
    TEST_RESULT(HeapPop, failed);
}

static void TestHeapIsEmpty(void)
{
    heap_t* heap = NULL;
    size_t failed = 0;
    int value = 42;
    
    TEST_START(HeapIsEmpty);
    
    heap = HeapCreate(IntCmp);
    
    if (!HeapIsEmpty(heap))
    {
        ++failed;
    }
    
    HeapInsert(heap, &value);
    
    if (HeapIsEmpty(heap))
    {
        ++failed;
    }
    
    HeapPop(heap);
    
    if (!HeapIsEmpty(heap))
    {
        ++failed;
    }
    
    HeapDestroy(heap);
    
    TEST_RESULT(HeapIsEmpty, failed);
}

static void TestHeapSize(void)
{
    heap_t* heap = NULL;
    size_t failed = 0;
    int values[] = {50, 30, 70, 20, 40};
    size_t i = 0;
    
    TEST_START(HeapSize);
    
    heap = HeapCreate(IntCmp);
    
    if (0 != HeapSize(heap))
    {
        ++failed;
    }
    
    for (i = 0; i < 5; ++i)
    {
        HeapInsert(heap, &values[i]);
        if ((i + 1) != HeapSize(heap))
        {
            ++failed;
            break;
        }
    }
    
    for (i = 5; i > 0; --i)
    {
        HeapPop(heap);
        if ((i - 1) != HeapSize(heap))
        {
            ++failed;
            break;
        }
    }
    
    HeapDestroy(heap);
    
    TEST_RESULT(HeapSize, failed);
}

static void TestHeapRemove(void)
{
    heap_t* heap = NULL;
    size_t failed = 0;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 10};
    int root_to_remove = 80;
    int to_remove = 40;
    int not_exist = 100;
    int* removed = NULL;

    size_t i = 0;
    
    TEST_START(HeapRemove);
    
    heap = HeapCreate(IntCmp);
    
    for (i = 0; i < 8; ++i)
    {
        HeapInsert(heap, &values[i]);
    }
    
    removed = (int*)HeapRemove(heap, IsMatch, &to_remove);
    if (NULL == removed)
    {
        ++failed;
    }
    else if (40 != *removed)
    {
        ++failed;
    }
    
    if (7 != HeapSize(heap))
    {
        ++failed;
    }
    
    removed = (int*)HeapRemove(heap, IsMatch, &root_to_remove);
    if (NULL == removed)
    {
        ++failed;
    }
    else if (80 != *removed)
    {
        ++failed;
    }
    
    if (6 != HeapSize(heap))
    {
        ++failed;
    }
    
    removed = (int*)HeapRemove(heap, IsMatch, &not_exist);
    if (NULL != removed)
    {
        ++failed;
    }
    
    HeapDestroy(heap);
    
    TEST_RESULT(HeapRemove, failed);
}


static void TestHeapWithDuplicates(void)
{
    heap_t* heap = NULL;
    size_t failed = 0;
    int values[] = {50, 30, 50, 20, 30, 50, 20};
    int expected[] = {50, 50, 50, 30, 30, 20, 20};
    size_t i = 0;
    int* pop_val = NULL;
    
    TEST_START(HeapWithDuplicates);
    
    heap = HeapCreate(IntCmp);
    
    for (i = 0; i < 7; ++i)
    {
        if (0 != HeapInsert(heap, &values[i]))
        {
            ++failed;
        }
    }
    
    if (7 != HeapSize(heap))
    {
        ++failed;
    }
    
    for (i = 0; i < 7; ++i)
    {
        pop_val = (int*)HeapPop(heap);
        if (NULL == pop_val)
        {
            ++failed;
        }
        else if (expected[i] != *pop_val)
        {
            ++failed;
        }
    }
    
    if (!HeapIsEmpty(heap))
    {
        ++failed;
    }
    
    HeapDestroy(heap);
    
    TEST_RESULT(HeapWithDuplicates, failed);
}

static void TestHeapRemoveDuplicates(void)
{
    heap_t* heap = NULL;
    size_t failed = 0;
    int values[] = {50, 30, 50, 20, 30, 50, 20};
    int to_remove = 50;
    int* removed = NULL;
    int* peek_val = NULL;
    size_t i = 0;
    
    TEST_START(HeapRemoveDuplicates);
    
    heap = HeapCreate(IntCmp);
    
    for (i = 0; i < 7; ++i)
    {
        HeapInsert(heap, &values[i]);
    }
    
    removed = (int*)HeapRemove(heap, IsMatch, &to_remove);
    if (NULL == removed)
    {
        ++failed;
    }
    else if (50 != *removed)
    {
        ++failed;
    }
    
    if (6 != HeapSize(heap))
    {
        ++failed;
    }
    
    peek_val = (int*)HeapPeek(heap);
    if (NULL == peek_val)
    {
        ++failed;
    }
    else if (50 != *peek_val)
    {
        ++failed;
    }
    
    HeapDestroy(heap);
    
    TEST_RESULT(HeapRemoveDuplicates, failed);
}

static void TestHeapAllDuplicates(void)
{
    heap_t* heap = NULL;
    size_t failed = 0;
    int values[] = {42, 42, 42, 42, 42};
    size_t i = 0;
    int* pop_val = NULL;
    
    TEST_START(HeapAllDuplicates);
    
    heap = HeapCreate(IntCmp);
    
    for (i = 0; i < 5; ++i)
    {
        if (0 != HeapInsert(heap, &values[i]))
        {
            ++failed;
        }
    }
    
    if (5 != HeapSize(heap))
    {
        ++failed;
    }
    
    for (i = 0; i < 5; ++i)
    {
        pop_val = (int*)HeapPop(heap);
        if (NULL == pop_val)
        {
            ++failed;
        }
        else if (42 != *pop_val)
        {
            ++failed;
        }
    }
    
    if (!HeapIsEmpty(heap))
    {
        ++failed;
    }
    
    HeapDestroy(heap);
    
    TEST_RESULT(HeapAllDuplicates, failed);
}

static void TestHeapPeekWithDuplicates(void)
{
    heap_t* heap = NULL;
    size_t failed = 0;
    int values[] = {50, 50, 30, 50, 20};
    int* peek_val = NULL;
    size_t i = 0;
    
    TEST_START(HeapPeekWithDuplicates);
    
    heap = HeapCreate(IntCmp);
    
    for (i = 0; i < 5; ++i)
    {
        HeapInsert(heap, &values[i]);
    }
    
    peek_val = (int*)HeapPeek(heap);
    if (NULL == peek_val)
    {
        ++failed;
    }
    else if (50 != *peek_val)
    {
        ++failed;
    }
    
    HeapPop(heap);
    
    peek_val = (int*)HeapPeek(heap);
    if (NULL == peek_val)
    {
        ++failed;
    }
    else if (50 != *peek_val)
    {
        ++failed;
    }
    
    HeapDestroy(heap);
    
    TEST_RESULT(HeapPeekWithDuplicates, failed);
}



int main(void)
{
    /* 
    int arr[10] = {0,1,2,3,4,5,6,7,8,9};
    int arr2[10] = {0,1,2,3,4,5,6,7,8,9};

    size_t size = 10;
    size_t i = 0;

    for (i = 0; i < size; ++i)
    {
        printf("----------------------------------main size: %ld\n", size - i);
        Floyd(arr + i, size - i);
    }

    printf("array unsorted: {");
    for (i = 0; i < size; ++i)
    {
        printf("%d, ",arr2[i]);

    }
    printf("}\n");

    printf("array sorted: {");
    for (i = 0; i < size; ++i)
    {
        printf("%d, ",arr[i]);

    }
    printf("}\n");
    
    */
   /* 
   */
    TestHeapCreate();
    TestHeapInsertAndPeek();
    TestHeapIsEmpty();
    TestHeapSize();
    TestHeapRemove();
    TestHeapPop();
    
    TestHeapWithDuplicates();
    TestHeapRemoveDuplicates();
    TestHeapAllDuplicates();
    TestHeapPeekWithDuplicates();
    TestHeapSortInt();
    return 0;
}

static void Floyd(int* arr, size_t size)
{
    int index_to_place = (size/2) - 1;
    
    while (index_to_place >= 0)
    {
        
        /* printf("Floyd\tsize: %ld, index_to_place: %ld\n",size, index_to_place); */
        HeapifyDown(arr, index_to_place, size);
        --index_to_place;
    }
}



static void HeapifyDown(int* arr, int index, size_t size)
{
        size_t left_child_index = 0;
    size_t right_child_index = 0;
    size_t current = 0;
    size_t larger_child_index = 0;
    int child_left = 0;
    int larger_child = 0;
    int child_right = 0;
    left_child_index = 2*index + 1;
    right_child_index = 2*index + 2;

    if(0 == size)
    {
        return;
    }

    while (left_child_index < size)
    {
        left_child_index = 2*index + 1;
        right_child_index = 2*index + 2;
        current = arr[index];
        
        larger_child_index = left_child_index;
        larger_child = arr[left_child_index];
        
        if (right_child_index < size)
        {
            child_right = arr[right_child_index];

            if (child_right > arr[left_child_index])
            {
                larger_child_index = right_child_index;
                larger_child = child_right;
            }
        }

        if (current < larger_child)
        {
            /* printf("swap %ld %ld\n", index, larger_child_index); */
            Swap(arr, index, larger_child_index);
            
            index = larger_child_index;
            left_child_index = 2*index + 1;
        }
        else
        {
            left_child_index = 2*index + 1;
            break;
        }
    }
}

static void Swap(int* arr, size_t a, size_t b)
{

    int tmp = arr[a];
    arr[a] = arr[b];
    arr[b] = tmp;
}


static void TestHeapSortInt()
{

	int arr1[RAND_ARRAY_SIZE];
	int arr2[RAND_ARRAY_SIZE];

    size_t i = 0;
	size_t count_tests = 10;
    int result = 0;
	size_t failed_count = 0;

	clock_t start_t = 0;
	clock_t end_t = 0;
	double total_t1 = 0;
	double total_t2 = 0;

    TEST_START(TestHeapSortInt);
	for (count_tests = 0; count_tests < 100; ++count_tests)
	{
		for (i = 0; i < RAND_ARRAY_SIZE; ++i)
		{
			srand(i);
			arr1[i] = rand() % RAND_ARRAY_SIZE;
			arr2[i] = arr1[i];
		}

		start_t = clock();
		
        HeapSort(arr1, RAND_ARRAY_SIZE);
		end_t = clock();
		total_t1 += (double)(end_t - start_t) / CLOCKS_PER_SEC;

		start_t = clock();
		qsort(arr2, RAND_ARRAY_SIZE, 4, QSCompare);
		end_t = clock();
		total_t2 += (double)(end_t - start_t) / CLOCKS_PER_SEC;
		
		for (i = 0; i < RAND_ARRAY_SIZE-1; ++i)
		{
			if (arr1[i] < arr1[i + 1])
			{
				failed_count += 1;
				break;
			}
		} 
	} 
    /* 
    HeapSort - Total time taken by CPU: 1.919957
    qsort - Total time taken by CPU: 0.070419
    qsort/HeapSort: 0.036677

    */

	printf("HeapSort - Total time taken by CPU: %f\n", total_t1  );
	printf("qsort - Total time taken by CPU: %f\n", total_t2  );
	printf("qsort/HeapSort: %f\n", total_t2/total_t1  );

	TEST_RESULT(TestHeapSortInt, failed_count);
}

static void HeapSort(int* arr, size_t size)
{
    size_t i = 0;
    for (i = 0; i < size; ++i)
    {
        /* printf("----------------------------------main size: %ld\n", size - i); */
        Floyd(arr + i, size - i);
    }
}


static int QSCompare(const void* a, const void* b)
{
	return *(int*)a - *(int*)b;
}

