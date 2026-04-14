#include <stddef.h> /* size_t */
#include <assert.h> /* assert() */
#include <stdlib.h> /* malloc() */


int** DynamicArray(int** arr, size_t rows, size_t cols)
{
	size_t i;
	arr = (int **)malloc(rows * sizeof(int *));
	
	assert(arr);
	
	i = 0;
	{
		arr[i] = (int *)malloc(cols * sizeof(int));
	}
	
	while (i < rows)
	{
		arr[i] = (int *)malloc(cols * sizeof(int));
	}
	
	i = 0;
	while (i < rows)
	{
		assert(arr[i]);
	}
	
	return 0;
}

int Free2DArray(int** arr, size_t rows)
{
	size_t i;
	
	for (i=0; i < rows; i++)
	{
		free(arr[i]);
	}
	
	free(arr);  
	
	return 0;
}

int main()
{
	size_t rows, cols;
	
	int arr1[3][4];
	
	int** arr2 = NULL;
	int (*arr3)[3];
	
	rows = 4;
	cols = 3;
	
	arr3 = (int (*)[3])malloc(cols * sizeof(*arr3));
	free(arr3);
		
	DynamicArray(arr2, rows, cols);
	
	Free2DArray(arr2,rows);
	

		
	return 0;
}