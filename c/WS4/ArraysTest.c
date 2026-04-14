#include "Arrays.h"
#include <stdio.h>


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

void TestJoseph()
{
	
	int i = 0;
	int n[14] =        {1,5,9,13,17,21,25,29,33,37,41,45,49,50};
	int real_joseph[] = {1,3,3,11,3 ,11,19,27,3 ,11,19,27,35,37};
	
	while( i < 14)
	{	
		if (JosephusProblem(n[i]) != real_joseph[i])
		{
			printf("Jo failed for n = %d, JosephusProblem = %d, real answer = %d\n", n[i], JosephusProblem(n[i]), real_joseph[i]);
			break;
		}
		++i;
	}
	if (i == 14)
	{
		printf("All joseph tests passed!\n");
	}
}


void SumArray(int res[], const int *const matrix[], size_t row, size_t col)
{
	size_t i, j;
	i = 0;
	while (i < row)
	{
		j = 0;
		while (j < col)
		{
			res[i] += matrix[i][j];
			++j;
		}
		++i;
	}
}

void TestSums()
{
	int* sums;
	int* expected_sum;
	int** arr;
	size_t i, j, k,failed_test;

	size_t rows[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
	size_t cols[10] = {4,5,7,4,8,2,77,4,6,3};
	int vals[10] = {4,8,5,6,2,6,4,5,7,8};
	failed_test = 0;
	i = 0;

	
	for (k = 0;k < 10; ++k)
	{
		sums = (int *)malloc(rows[k] * sizeof(int));
		expected_sum = (int *)malloc(rows[k] * sizeof(int));
		for (i = 0; i < rows[k]; ++i)
		{
			sums[i] = 0;
			expected_sum[i] = 0;
		}
		
		
		assert(sums);
		assert(expected_sum);
		
		arr = (int**)malloc(rows[k] * sizeof(int*));
		assert(arr);
		
		for (i = 0; i < rows[k]; ++i)
		{
			arr[i] = (int *)malloc(cols[k] * sizeof(int));
			assert(arr[i]);
		}
		
		
		for (i = 0; i < rows[k]; ++i)
		{
			expected_sum[i] = vals[k] * cols[k];
		}
		
		for (i = 0; i < rows[k]; ++i)
		{
			for (j = 0; j < cols[k]; ++j)
			{
				arr[i][j] = vals[k];
			}
		}
		
		SumArray(sums, (const int *const *)arr, rows[k], cols[k]);
		
		for (i = 0; i < rows[k]; ++i)
		{
			if (sums[i] != expected_sum[i])
			{
				printf("Test number %ld failed\n", k);
				printf("sums[%ld] = %d, expected_sum[%ld] = %d\n", i, sums[i], i, expected_sum[i]);
				failed_test = 1;
			}
		}
		
		Free2DArray(arr, rows[k]);
		
		
		free(sums);
		free(expected_sum);
	}
	if (failed_test == 0)
	{
		printf("All tests passed!\n");
	}
}


int main(int argc, char* argv[], char** envp)

{
	(void)argc;
	(void)envp;
    (void)argv;
	
	
	TestSums();
	PrintDataTypes(envp);
	TestJoseph();
	Environment(envp);
	/*
	*/
	return 0;


}
/*
gd Arrays.c ArraysTest.c -o arrays.out; ./arrays.out
*/