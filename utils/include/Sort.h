#ifndef __SORT_H__
#define __SORT_H__

#include <stddef.h> /*size_t*/

typedef int (*cmp_func)(int var1, int var2);

/* int BubbleSortVoid(void* arr, size_t size, size_t elem_size, cmp_func cmp); */
void BubbleSort(int arr[], size_t size);
void SelectionSort(int arr[], size_t size);
void InsertionSort(int arr[], size_t size);

void CountSort(int arr[], size_t size, int sorted_arr[], size_t mod);
void RadixSort(int arr[], size_t size, int sorted_arr[]);

int* BinarySearchIterative(const int* arr, size_t size, int elem);

int* BinarySearchRecursive(const int* arr, size_t size, int elem);

int MergeSort(int* arr, size_t size);


/*
    base − It represents pointer to the first element of the array to be sorted.

    nitems − It represents number of element in the array.

    element_size − It represents size of each element in the array.

    compare − It represent a function pointer to a comparison function that compares two elements.
*/
void QuickSort(void* base, size_t nitems, size_t element_size, int (*compare)(const void* , const void*));

#endif /* __SORT_H__ */