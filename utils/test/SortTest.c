
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <stdlib.h>
#include <time.h>

#include "Sort.h"

#define SORT_NAME(name) #name
#define RAND_ARRAY_SIZE 5000


#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))


typedef void (sort_func)(int arr[], size_t size);
static int IntCompareDesc(const void* a, const void* b);
static void TestBinarySearchRecursive();
static void TestBinarySearchIterative();
static void TestMergeSort(void);

static void TestQuickSortInt();
static int QSCompare(const void* a, const void* b);

/*

static int IntCompareAsc(int a, int b);
static int CharCompareDesc(void* a, void* b);
static int CharCompareAsc(void* a, void* b);

static void PrintArrChars(char arr[], size_t size); 
*/
static void PrintDuration(size_t seconds);

size_t big_sorted_size = 300;
int big_sorted[300] = {
        7, 12, 15, 18, 23, 29, 31, 34, 38, 42,
        47, 51, 56, 61, 65, 69, 74, 78, 83, 87,
        91, 96, 101, 105, 110, 114, 119, 123, 128, 132,
        137, 141, 146, 150, 155, 159, 164, 168, 173, 177,
        182, 186, 191, 195, 200, 204, 209, 213, 218, 222,
        227, 231, 236, 240, 245, 249, 254, 258, 263, 267,
        272, 276, 281, 285, 290, 294, 299, 303, 308, 312,
        317, 321, 326, 330, 335, 339, 344, 348, 353, 357,
        362, 366, 371, 375, 380, 384, 389, 393, 398, 402,
        407, 411, 416, 420, 425, 429, 434, 438, 443, 447,
        452, 456, 461, 465, 470, 474, 479, 483, 488, 492,
        497, 501, 506, 510, 515, 519, 524, 528, 533, 537,
        542, 546, 551, 555, 560, 564, 569, 573, 578, 582,
        587, 591, 596, 600, 605, 609, 614, 618, 623, 627,
        632, 636, 641, 645, 650, 654, 659, 663, 668, 672,
        677, 681, 686, 690, 695, 699, 704, 708, 713, 717,
        722, 726, 731, 735, 740, 744, 749, 753, 758, 762,
        767, 771, 776, 780, 785, 789, 794, 798, 803, 807,
        812, 816, 821, 825, 830, 834, 839, 843, 848, 852,
        857, 861, 866, 870, 875, 879, 884, 888, 893, 897,
        902, 906, 911, 915, 920, 924, 929, 933, 938, 942,
        947, 951, 956, 960, 965, 969, 974, 978, 983, 987,
        992, 996, 1000, 1004, 1009, 1013, 1018, 1022, 1027, 1031,
        1036, 1040, 1045, 1049, 1054, 1058, 1063, 1067, 1072, 1076,
        1081, 1085, 1090, 1094, 1099, 1103, 1108, 1112, 1117, 1121,
        1126, 1130, 1135, 1139, 1144, 1148, 1153, 1157, 1162, 1166,
        1171, 1175, 1180, 1184, 1189, 1193, 1198, 1202, 1207, 1211,
        1216, 1220, 1225, 1229, 1234, 1238, 1243, 1247, 1252, 1256,
        1261, 1265, 1270, 1274, 1279, 1283, 1288, 1292, 1297, 1301,
        1306, 1310, 1315, 1319, 1324, 1328, 1333, 1337, 1342, 1346
    };

/* 
static void PrintArrChars(char arr[], size_t size)
{
	size_t i = 0;
	printf("Printing array: [");
	for (i = 0; i < size; ++i)
	{
		printf("%c ", arr[i]);
	}
	printf("] \n");

} */



void RunSort(int int_arr[],  size_t size, sort_func sorter)
{
	clock_t start_t = 0;
	clock_t end_t = 0;
	double total_t = 0;


	start_t = clock();
	printf("Starting of the program, start_t = %ld\n", start_t);

	sorter(int_arr, size);
	end_t = clock();
	total_t = (double)(end_t - start_t) / CLOCKS_PER_SEC;

	printf("Total time taken by CPU: %f\n\n", total_t  );

	
	/* PrintArr(int_arr, size); */
}


void BubbleSortTestInts(int int_arr[],  size_t size)
{
	clock_t start_t = 0;
	clock_t end_t = 0;
	double total_t = 0;


	/* int int_arr[10] = {4,7,3,2,8,8,5,3,0,6}; */
	printf("=== Bubble Sort ===\n");
	printf("Before Sort\n");
	/* PrintArr(int_arr, size); */
	
	printf("After Sort\n");
	
	start_t = clock();
	printf("Starting of the program, start_t = %ld\n", start_t);

	BubbleSort(int_arr, size);
	end_t = clock();
	total_t = (double)(end_t - start_t) / CLOCKS_PER_SEC;

	printf("Total time taken by CPU: %f\n", total_t  );

	
	/* PrintArr(int_arr, size); */
}

void SelectionSortTestInts(int int_arr[],  size_t size)
{
	size_t start_time = 0;
	
	/* int int_arr[10] = {4,7,3,2,8,8,5,3,0,6}; */
	printf("=== Selection Sort ===\n");
	printf("Before Sort\n");
	/* PrintArr(int_arr, size); */
	
	printf("After Sort\n");
	start_time = time(NULL);
	SelectionSort(int_arr, size);
	PrintDuration(time(NULL) - start_time);
	
	/* PrintArr(int_arr, size); */
}

void InsertionSortTestInts(int int_arr[],  size_t size)
{
	size_t start_time = 0;
	
	/* int int_arr[10] = {4,7,3,2,8,8,5,3,0,6}; */
	printf("=== Insertion Sort ===\n");
	printf("Before Sort\n");
	/* PrintArr(int_arr, size); */
	
	printf("After Sort\n");
	start_time = time(NULL);
	InsertionSort(int_arr, size);
	PrintDuration(time(NULL) - start_time);
	
	/* PrintArr(int_arr, size); */
}

void RunN2Sorts()
{
	size_t i = 0;
	size_t size = 5000;
	/* int val = 0; */
	clock_t start_t = 0;
	clock_t end_t = 0;
	double total_t = 0;
	int arr1[5000] = {0};
	int arr2[5000] = {0};
	int arr3[5000] = {0};
	int arr4[5000] = {0};
	int ans = 1;

	for (i=0; i<size; i++)
	{
		/* val = rand() % size; */
		arr1[i] = size - i;
		arr2[i] = size - i;
		arr3[i] = size - i;
		arr4[i] = size - i;
	}
	
	RunSort(arr1, size, BubbleSort);
	RunSort(arr2, size, SelectionSort);
	RunSort(arr3, size, InsertionSort);
	
	
	printf("==========qsort Sort==========\n");
	start_t = clock();
	printf("Starting of the program, start_t = %ld\n", start_t);

	qsort(arr4,   size, sizeof(arr4[0]), IntCompareDesc);
	end_t = clock();
	total_t = (double)(end_t - start_t) / CLOCKS_PER_SEC;

	printf("Total time taken by CPU: %f\n", total_t  );
	i=0;
	while (size > i)
	{
		ans *= (arr4[i] == arr1[i]);
		ans *= (arr4[i] == arr2[i]);
		ans *= (arr4[i] == arr3[i]);
		i++;
	}
	printf("RunN2Sorts == qsort : %d\n", ans);
	
}

void RunCount(void)
{
	size_t i = 0;
	size_t size = 50;
	int arr1[50] = {0};
	int sorted_arr[50] = {0};
	
	for (i=0; i<size; i++)
	{
		arr1[i] = (size - i) % 100;
	}
	/* PrintArr(arr1, size); */
	CountSort(arr1, size, sorted_arr,0);
	/* PrintArr(sorted_arr, size); */
	

	
} 
/* 
void BubbleSortTestChars()
{
	
	char ch_arr[10] = {'h','f','w','k','v','r','g','a','d','b'};
	
	printf("Before Sort");
	PrintArrChars(ch_arr, 10);
	
	printf("After Desc Sort");
	BubbleSort(ch_arr, 10, sizeof(char), CharCompareDesc);
	PrintArrChars(ch_arr, 10);
	
	printf("Before Asc Sort");
	BubbleSort(ch_arr, 10, sizeof(char), CharCompareAsc);
	PrintArrChars(ch_arr, 10);
	
} */

void TestRadix(void)
{
	size_t i = 0;
	size_t size = 500000;
	/* int arr_original[500000] = {0}; */
	int arr_for_radix[500000] = {0};
	int arr_for_qsort[500000] = {0};
	int sorted_arr[500000] = {0};
	int ans = 1;
	clock_t start_t = 0;
	clock_t end_t = 0;
	double total_t = 0;

	for (i=0; i<size; i++)
	{
		/* arr_original[i] = (size - i) % size; */
		arr_for_radix[i] = (size - i) % size;
		arr_for_qsort[i] = (size - i) % size;
	}
	
	
	printf("===========Radix===========\n");
	start_t = clock();
	printf("Starting of the program, start_t = %ld\n", start_t);

	
	RadixSort(arr_for_radix, size, sorted_arr);
	end_t = clock();
	total_t = (double)(end_t - start_t) / CLOCKS_PER_SEC;

	printf("Total time taken by CPU: %f\n", total_t  );
	
	printf("===========QSORT===========\n");
	start_t = clock();
	printf("Starting of the program, start_t = %ld\n", start_t);

	
	qsort(arr_for_qsort,   size, sizeof(arr_for_qsort[0]), IntCompareDesc);
	end_t = clock();
	total_t = (double)(end_t - start_t) / CLOCKS_PER_SEC;

	printf("Total time taken by CPU: %f\n", total_t  );
	
	i=0;
	while (size > i)
	{
		ans *= (arr_for_qsort[i] == sorted_arr[i]);
		i++;
	}
	printf("radix == qsort : %d\n", ans);
}
int main()
{
	/* 
	*/
	RunN2Sorts();
	RunCount();
	TestRadix();
	

	
	TestBinarySearchIterative();
	TestBinarySearchRecursive();

	TestMergeSort();
	TestQuickSortInt();
	
	return 0;
}


static void PrintDuration(size_t seconds)
{
	size_t minutes = seconds / 60;
	size_t secs = seconds % 60;
	
	printf("%02ld:%02ld\n", minutes, secs);
	
}


static int IntCompareDesc(const void* a, const void* b)
{
	return *(int*)a-*(int*)b;
}

static void TestBinarySearchIterative()
{
	size_t i=0;	
	size_t failed_count = 0;
	int found_item = -1;
	TEST_START(TestBinarySearchIterative);
	for(i=0; i < big_sorted_size ; i++)
	{
		found_item = *(int*)BinarySearchIterative(big_sorted, big_sorted_size, big_sorted[i]);
		if (big_sorted[i] != found_item)
		{
			printf("failed for index %d returbed %d\n", big_sorted[i], found_item);
			++failed_count;
		}

	}
	TEST_RESULT(TestBinarySearchIterative, failed_count);
}
static void TestBinarySearchRecursive()
{
	size_t i=0;	
	size_t failed_count = 0;
	int found_item = -1;
	TEST_START(TestBinarySearchRecursive);
	for(i=0; i < big_sorted_size ; i++)
	{
		found_item = *(int*)BinarySearchRecursive(big_sorted, big_sorted_size, big_sorted[i]);
		if (big_sorted[i] != found_item)
		{
			printf("failed for index %d returbed %d\n", big_sorted[i], found_item);
			++failed_count;
		}

	}
	TEST_RESULT(TestBinarySearchRecursive, failed_count);
}

static void TestMergeSort(void)
{
	int arr[RAND_ARRAY_SIZE];
    size_t i = 0;
/*     int result = 0; */
	size_t count_tests = 10;

	size_t failed_count = 0;

	TEST_START(TestBinarySearchRecursive);
	for (count_tests = 0; count_tests < 100; ++count_tests)
	{
		for (i = 0; i < RAND_ARRAY_SIZE; ++i)
		{
			arr[i] = rand() % RAND_ARRAY_SIZE;
		}

		if (0 != MergeSort(arr, RAND_ARRAY_SIZE))
		{
			failed_count = 1;
		}
		else
		{
			for (i = 0; i < RAND_ARRAY_SIZE-1; ++i)
			{
				if (arr[i] > arr[i + 1])
				{
					failed_count += 1;
					break;
				}
			}

		}
	}
	TEST_RESULT(TestMergeSort, failed_count);


}


static void TestQuickSortInt()
{

	int arr1[RAND_ARRAY_SIZE];
	int arr2[RAND_ARRAY_SIZE];

    size_t i = 0;
	size_t count_tests = 10;
    /* int result = 0; */
	size_t failed_count = 0;

	clock_t start_t = 0;
	clock_t end_t = 0;
	double total_t1 = 0;
	double total_t2 = 0;


	
	
	
	TEST_START(TestQuickSortInt);
	for (count_tests = 0; count_tests < 100; ++count_tests)
	{
		for (i = 0; i < RAND_ARRAY_SIZE; ++i)
		{
			srand(i);
			arr1[i] = rand() % RAND_ARRAY_SIZE;
			arr2[i] = arr1[i];
		}

		start_t = clock();
		QuickSort(arr1, RAND_ARRAY_SIZE, 4, QSCompare);
		end_t = clock();
		total_t1 += (double)(end_t - start_t) / CLOCKS_PER_SEC;

		start_t = clock();
		qsort(arr2, RAND_ARRAY_SIZE, 4, QSCompare);
		end_t = clock();
		total_t2 += (double)(end_t - start_t) / CLOCKS_PER_SEC;
		
		for (i = 0; i < RAND_ARRAY_SIZE-1; ++i)
		{
			if (arr1[i] > arr1[i + 1])
			{
				failed_count += 1;
				break;
			}
		} 
	} 
	/*	
	Non optimize:
	QuickSort - Total time taken by CPU: 0.170082
	qsort - Total time taken by CPU: 0.051094
	qsort/QuickSort: 0.300408

	Optimized:
	QuickSort - Total time taken by CPU: 0.160399
	qsort - Total time taken by CPU: 0.037919
	qsort/QuickSort: 0.236404

	*/


	printf("QuickSort - Total time taken by CPU: %f\n", total_t1  );
	printf("qsort - Total time taken by CPU: %f\n", total_t2  );
	printf("qsort/QuickSort: %f\n", total_t2/total_t1  );

	TEST_RESULT(TestQuickSortInt, failed_count);
}

static int QSCompare(const void* a, const void* b)
{
	return *(int*)a - *(int*)b;
}
	