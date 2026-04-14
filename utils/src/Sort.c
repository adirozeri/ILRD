/******************************************************************************
File: Sort.c
Name: Adir Ozeri
Date: 03-12-2025
Reviewer: Nadav
******************************************************************************/
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */
#include <string.h> /* memmove */
#include <stdio.h> /* printf */

#include "Sort.h"

#define SUCCESS 0
#define FAILURE 1
#define DIGIT(num,x) (((num)/Pow(10,(x)))%10)
#define TRUE 1
#define FALSE 0

#define LEFTISSMALLER(a,b) cmp(a, b) < 0
#define BUFFER_SIZE 256
static int* BinarySerchRecursiveHelper(const int* arr, size_t left, size_t right, int value);
static void MergeCombine( int* arr, size_t left, size_t mid, size_t right, int* temp);
static size_t Partition(void* arr, size_t left, size_t right, size_t element_size, int (*compare)(const void* , const void*));
void MergeSortHelper( int* arr, size_t left, size_t right, int* buffer);
static void QuickSortHelper(void* base, size_t left, size_t right, size_t element_size, int (*compare)(const void* , const void*));
static void Swap(void* arr, size_t index1, size_t index2, size_t element_size);
static size_t Partition2(void* arr, size_t left, size_t right, size_t element_size, int (*compare)(const void* , const void*));

#define MAX(a,b) ((a) < (b)) ? (b) : (a)
#define MIN(a,b) ((a) < (b)) ? (a) : (b)
void copy_array(int target[], const int source[], size_t size) {
    size_t i;
    for (i = 0; i < size; i++) {
        target[i] = source[i];
    }
}

static int Pow(int x, size_t p)
{
	int tmp = 1;
	while (p-- > 0)
	{
		tmp *= x;
	}
	return tmp;
}

static void PrintArr(int arr[], size_t size)
{
	size_t i = 0;
	printf("Printing array: [");
	for (i = 0; i < size; ++i)
	{
		printf("%d ", arr[i]);
	}
	printf("] \n");

}


void SelectionSort(int arr[], size_t size)
{
    size_t i = 0;
    size_t j = 0;
    int tmp = 0;
    
	printf("==========Bubble Sort==========\n");
    for (i = 0; i < size ; ++i)
    {
        for (j = 0; j < size; ++j)
        {
            if (arr[i] < arr[j])
            {
                tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
            }
        }
    }
    
}


void SelectionSort(int arr[], size_t size)
{
	size_t i = 0;
	size_t j = 0;
	size_t min_loc = 0;
	int tmp = 0;
	printf("==========Selection Sort==========\n");
	for (i = 0; i < size ; ++i)
    {
		min_loc = i;
        for (j = i+1; j < size ; ++j)
        {
			if (arr[j] <= arr[min_loc])
			{
				min_loc = j;
			}
		}
		tmp = arr[i];
		arr[i] = arr[min_loc];
		arr[min_loc] = tmp;
		
	}
	
}

void InsertionSort(int arr[], size_t size)
{
	size_t i = 0;
	int j = 0;
	
	int tmp = 0;
	printf("==========Insertion Sort==========\n");
	for (i = 0; i < size-1 ; ++i)
    {
		j=i;
		while (0<=j && arr[j+1] < arr[j])
		{
			tmp = arr[j+1];
			arr[j+1] = arr[j];
			arr[j] = tmp;
			j-- ;
		}
	}
}

void CountSort(int arr[], size_t size, int sorted_arr[], size_t mod)
{
	int max_val = 0;
	size_t i = 0;
	
	size_t* counts = NULL;

	for (i=0; i < size; i++)
	{
		max_val = max_val <  DIGIT(arr[i],mod) ?  DIGIT(arr[i],mod) : max_val;
	}
		
	counts = (size_t*)malloc(sizeof(size_t)*(max_val+1));
	
	for (i=0; i < (size_t)(max_val+1); i++)
	{
		counts[i] = 0;
	}
	
	for (i=0; i < size; i++)
	{
		++counts[DIGIT(arr[i],mod)];
	}

	for (i=1; i < (size_t)(max_val+1); i++)
	{
		counts[i] += counts[i-1];
	}
	
	for (i=1; i <= size; i++)
	{
		counts[DIGIT(arr[size-i],mod)] -= 1;
		sorted_arr[counts[DIGIT(arr[size-i],mod)]] = arr[size-i];
	}
	
	free(counts);
	
}

void RadixSort(int arr[], size_t size, int arr_sorted[])
{
	int max_val = 0;
	size_t i = 0;
	size_t total_digits = 0;
	
	for (i=0; i < size; i++)
	{
		max_val = max_val < arr[i] ? arr[i] : max_val;
	}

	while (max_val % 10 != 0)
	{
		max_val /= 10;
		++total_digits;
	}

	for (i = 0; i < total_digits; i++)
	{
		CountSort(arr, size, arr_sorted, i);
		copy_array(arr,arr_sorted,size);
	}
	
}
int* BinarySearchIterative(const int* arr, size_t size, int elem)
{
	size_t mid = 0;
	size_t right = size - 1;
	size_t left = 0;

	while (left <= right)
	{
		mid = left + (right - left) / 2;
		if (elem == arr[mid])
		{
			return (int*)(arr + mid);
		}
		
		if(elem < arr[mid])
		{
			if (0 == mid)
            {
                break;
            }

			right = mid - 1;
		}
		else
		{
			left = mid + 1;
		}

	}
	return NULL;
}

int* BinarySearchRecursive(const int* arr, size_t size, int elem)
{
	
	return BinarySerchRecursiveHelper(arr, 0, size-1, elem);
}

static int* BinarySerchRecursiveHelper(const int* arr, size_t left, size_t right, int value)
{
	size_t mid = 0;
	
	mid = (right + left) / 2;
	if (value == arr[mid])
	{
		return (int*)(arr + mid);
	}
	
	if (value < arr[mid])
	{
		BinarySerchRecursiveHelper(arr, left, mid-1, value);
	}
	else
	{
		BinarySerchRecursiveHelper(arr, mid+1, right, value);
	}
}

int MergeSort(int* arr, size_t size)
{
	int* buffer = malloc(size * sizeof(int));
	size_t i = 0;

	if (buffer == NULL)
	{
		return 1;
	}
	MergeSortHelper(arr,0, size-1, buffer);
	

	free(buffer);
	return 0;

}

void MergeSortHelper( int* arr, size_t left, size_t right, int* buffer)
{
	size_t mid = 0;

    if (left == right)
    {
        return;
    }

    mid = left + (right - left) / 2;

    MergeSortHelper(arr, left, mid, buffer);
    MergeSortHelper(arr, mid + 1, right, buffer);
    MergeCombine(arr, left, mid, right, buffer);

}

static void MergeCombine( int* arr, size_t left, size_t mid, size_t right, int* temp)
{

	size_t k = left;
	size_t i = left;
	size_t j = mid+1;
	
	while (i <= mid && j <= right)
	{
		if (arr[i] <= arr[j])
		{
			temp[k] = arr[i];
			++i;
		}
		else
		{
			temp[k] = arr[j];
			++j;
		}
		++k;
	}

	while (i <= mid)
	{
		temp[k] = arr[i];
		++k;
		++i;
	}

	while (j <= right)
	{
		temp[k] = arr[j];
		++k;
		++j;
	}
	for (i = left; i <= right; ++i)
    {
        arr[i] = temp[i];
    }


}



void QuickSort(void* base, size_t nitems, size_t element_size, int (*compare)(const void* , const void*))
{
	QuickSortHelper(base, 0, nitems-1, element_size, compare);
}


static void QuickSortHelper(void* base, size_t left, size_t right, size_t element_size, int (*compare)(const void* , const void*))
{

	size_t partition = 0;

	if (left == right)
	{
		return; 
	}
	
	partition = Partition(base, left, right, element_size, compare);
	if (partition > left)
	{
		QuickSortHelper(base, left, partition - 1, element_size, compare);
	}
	if (partition < right)
	{
		QuickSortHelper(base, partition + 1, right, element_size, compare);
	}
}

static size_t Partition(void* arr, size_t left, size_t right, size_t element_size, int (*compare)(const void* , const void*))
{
	size_t pivot = right;  
	int larger = left;
	int smaller = larger - 1;

	while (larger < pivot)
	{
		if (compare((char*)arr + larger*element_size,(char*)arr + pivot*element_size) < 0)
		{
			++smaller;
			Swap(arr, smaller, larger, element_size);
		}
		++larger;
	}
	++smaller;
	Swap(arr, smaller, pivot, element_size);
	return smaller;
}



static void Swap(void* arr, size_t index1, size_t index2, size_t element_size)
{
	char buffer[BUFFER_SIZE];
	size_t total_moved = 0;
	size_t chunk_size = 0;

	while(total_moved < element_size)
	{
		chunk_size = element_size - total_moved < BUFFER_SIZE ? element_size - total_moved : BUFFER_SIZE;
		memmove(buffer, (char*)arr + ((index1 * element_size) + total_moved), chunk_size);
		memmove((char*)arr + ((index1 * element_size) + total_moved), (char*)arr + ((index2 * element_size) + total_moved), chunk_size);
		memmove((char*)arr + ((index2 * element_size) + total_moved), buffer, chunk_size);
		total_moved += chunk_size;
	}
}

