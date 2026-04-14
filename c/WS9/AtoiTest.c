#include "Atoi.h"
#include <stdio.h> /* printf(), sprintf() */
#include <string.h> /* strcmp()  */
#include <stdlib.h> /* atoi() */

#define ATOI_TEST_SIZE 50

#define INT_MAX 2147483647
#define INT_MIN -2147483648
#define INT_MAX_STR "2147483647"
#define INT_MIN_STR "-2147483648"
#define INT_MAX_PLUS_1 "2147483648"
#define INT_MIN_MINUS_1 "-2147483649"

#define SUCCESS 0
#define ERANGE 34

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define RESET "\033[0m"

void TestItoaBase10()
{
	int test_num;
	char test_str[15];
	char expected_str[15];
	int failed_test = 0;
	
	printf("Test for ItoaBase10 started\n");
	for (test_num = -11; test_num < 11; ++test_num)
	{
		test_str[0] = '\0';
		expected_str[0] = '\0';
		ItoaBase10(test_num, test_str);
		sprintf(expected_str, "%d", test_num);
		if (strcmp(test_str, expected_str) != 0)
		{
			printf("%d expected %s actual %s\n",test_num, expected_str, test_str);
			++failed_test;
		}
	}
	printf(failed_test ? RED"Test for ItoaBase10 failed. See errors above.\n"RESET : GREEN "Test for ItoaBase10 finished successfully.\n" RESET);
}

void TestAtoiBase10()
{
	
	size_t i;
	int	my_sol, atoi_sol, errno1;
	char* test_strings[11] = {INT_MAX_STR,INT_MIN_STR,INT_MAX_PLUS_1,INT_MIN_MINUS_1,"0","k'42","\n","\bf\bf","666","\0","12345"};
	int errno_arr[11] = {SUCCESS, SUCCESS, ERANGE, ERANGE, SUCCESS, SUCCESS,SUCCESS,SUCCESS, SUCCESS,SUCCESS, SUCCESS};
	size_t size = 11;
	size_t failed_test = 0;
	
	printf("Test for AtoiBase10 started\n");
	for (i = 0; i < size; ++i)
	{
		errno = 0;
		my_sol = AtoiBase10(test_strings[i]);
		errno1 = errno;
		atoi_sol = atoi(test_strings[i]);
		
		if (errno1 == errno_arr[i])
		{
			if (errno1 == 0 && my_sol != atoi_sol)
			{
				printf("%ld - original string: %-10s my answer: %-10d atoi_sol: %-10d, my errno: %-3d, expected errno: %d\n",
				i, test_strings[i],  my_sol, atoi_sol, errno1, errno_arr[i]);
				++failed_test;
			}
		}
		else
		{
			printf("%ld - original string: %-10s my answer: %-10d atoi_sol: %-10d, my errno: %-3d, expected errno: %d\n",
				i, test_strings[i],  my_sol, atoi_sol, errno1, errno_arr[i]);
			++failed_test;
		}
	}
	printf(failed_test ? RED"Test for AtoiBase10 failed. See errors above.\n"RESET : (GREEN "Test for AtoiBase10 finished successfully.\n" RESET));
}


void TestAtoi()
{
	
	size_t i = 0;
	int my_sol = 0;
	int expected = 0;
	int errno1 = 0;

	const char* test_strings[ATOI_TEST_SIZE] = {"42", "2147483648", "-2147483649", "ff", "789xyz", "123abc", "zzz999", "101010ghj", "777abc",
									"ghijk", "1111", "321", "456def", "qwerty", "10101", "999", "abc123", "zzz", "1a2b3c", "fedcba",
									"7777777777","xyz", "101", "555", "beef", "12345", "aaa", "ghi", "ijk", "1000000000",
									INT_MAX_STR,INT_MIN_STR,INT_MAX_PLUS_1,INT_MIN_MINUS_1,
									INT_MAX_STR,INT_MIN_STR,INT_MAX_PLUS_1,INT_MIN_MINUS_1,
									INT_MAX_STR,INT_MIN_STR,INT_MAX_PLUS_1,INT_MIN_MINUS_1,
									INT_MAX_STR,INT_MIN_STR,INT_MAX_PLUS_1,INT_MIN_MINUS_1,
									INT_MAX_STR,INT_MIN_STR,INT_MAX_PLUS_1,"adfgadfg"
									};
	size_t base_arr[ATOI_TEST_SIZE] = {10, 10, 10, 16, 8, 10, 36, 2, 8, 20, 2, 3, 16, 26, 2, 10, 16, 36, 16, 16, 8, 26, 2, 6, 16, 7, 11, 18, 20, 10,
						4,5,6,7,
						8,9,10,11,
						11,12,13,14,
						15,16,17,18,
						19,20,21,22
						
						};
	int expected_result[ATOI_TEST_SIZE] = {42, 2147483647, -2147483648, 255, 7, 123, 46655999, 42, 511, 135179, 15, 0, 4550127,
								0, 21, 999, 11256099, 46655, 1715004, 16702650, 1073741823, 0, 5, 215, 48879, 3267,
								1330, 305, 379, 1000000000,
								9,-59,82,-109,
								9020,-841031063,0,0,
								0,0,0,0,
								0,0,0,0,
								0,0,0,2
								};
	int errno_arr[ATOI_TEST_SIZE] = {SUCCESS, ERANGE, ERANGE, SUCCESS, SUCCESS, SUCCESS, ERANGE, SUCCESS, SUCCESS, SUCCESS,
						 SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS,
						 SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS, SUCCESS,
						 
						 SUCCESS, SUCCESS, SUCCESS, SUCCESS,
						 SUCCESS, SUCCESS, ERANGE, ERANGE,
						 ERANGE, ERANGE, ERANGE, ERANGE,
						 ERANGE, ERANGE, ERANGE, ERANGE,
						ERANGE, ERANGE, ERANGE, ERANGE						 
						 };
	
	size_t size = ATOI_TEST_SIZE;
	size_t failed_test = 0;
	
	printf("Test for Atoi started\n");
	for (i = 0; i < size; ++i)
	{
		errno = 0;
		my_sol = Atoi(test_strings[i],base_arr[i]);
		errno1 = errno;
		expected = expected_result[i];
		
		if (errno1 == errno_arr[i])
		{
			if (errno1 == 0 && my_sol != expected)
			{
				printf("%ld - original string: %-12s base %2ld, my answer: %10d expected: %10d, my errno: %3d, expected errno: %d\n", i, test_strings[i], base_arr[i], my_sol, expected, errno1, errno_arr[i]);
				++failed_test;
			}
			
			
		}
		else
		{
				printf("%ld - original string: %-12s base %2ld, my answer: %10d expected: %10d, my errno: %3d, expected errno: %d\n", i, test_strings[i], base_arr[i], my_sol, expected, errno1, errno_arr[i]);
				++failed_test;
		}
	}
	printf(failed_test ? RED"Test for Atoi failed. See errors above.\n"RESET : GREEN "Test for Atoi finished successfully.\n" RESET);
}


void TestItoa()
{
	
	char test_str[100];
	size_t test_num = 0;
	char* expected_str = 0;  
	int failed_test = 0;

	int numbers[10] = {42,-255,0,1024,-1,16777215,-32768,999,-999,7};
	int base[10] = {10,16,2, 8, 10,16,2, 36,10,3};
	char* expected[10] = {"42","-ff","0","2000","-1","ffffff","-1000000000000000","rr","-999","21"};
	
	printf("Test for Itoa started\n");
	for (test_num = 0; test_num < 10; ++test_num)
	{
		test_str[0] = '\0';

		Itoa(numbers[test_num], test_str, base[test_num]);
		expected_str = expected[test_num];
		
		if (strcmp(test_str, expected_str) != 0)
		{
			printf("%d base %d expected %s actual %s\n",numbers[test_num], base[test_num], expected_str, test_str);
			++failed_test;
		}
	}
	printf(failed_test ? RED"Test for Itoa failed. See errors above.\n"RESET : GREEN "Test for Itoa finished successfully.\n" RESET);
}

void TestOnlyInFirstTwoArray()
{
	char arr1[] = {'d','f','d',':','e'};
	char arr2[] = {'d','g',':'};
	char arr3[] = {'f','g','c'};
	size_t size1 = 5;
	size_t size2 = 3;
	size_t size3 = 3;
	
	printf("Test for OnlyInFirstTwoArray started\n");
	OnlyInFirstTwoArray(arr1, arr2, arr3, size1, size2, size3);
	printf(GREEN "Test for OnlyInFirstTwoArray finished.\n" RESET);
	
}

int main()
{		
	TestAtoiBase10();
	TestItoaBase10();
	TestItoa();
	TestAtoi();
	TestOnlyInFirstTwoArray();
	
	return 1;
}