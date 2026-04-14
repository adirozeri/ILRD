#include "Pointers2.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

size_t ArrSize(char* arr[])
{
	size_t arr_size;
	
	arr_size = 0;
	while (strcmp(arr[arr_size], "EOARR"))
	{
			++arr_size;
	}
	
	return arr_size;
}



void TestIsPalindrom()
{
	size_t i, failed_test;
	int is_palindrome;
	char* test_strings[] = {"a","aba","abba","abnba","vaav ", " vaav", "as", "Asa", "ASA","EOARR"};
	int expected[] = {1,1,1,1,0,0,0,0,1};
	
	size_t total_tests = ArrSize(test_strings);
	
	printf("######################IsPalindrome##########################\n");
	printf("total test = %ld\n", total_tests);
	failed_test = 0;
	for (i = 0; i < total_tests; ++i)
	{
		is_palindrome = IsPalindrome(test_strings[i]);
		if (is_palindrome != expected[i])
		{
			printf("failed test for string: %s\n", test_strings[i]);
			++failed_test;
		}
	}
	printf("Total failed tests: %ld\n", failed_test);
}



int main()
{
	/*
	TestIsPalindrom();
	SevenBoom(1,30);
	SevenBoom(31,60);
	SevenBoom(30,2);
	*/
	char string[] =  "   12    34    56       78    123456789   ";
	char string1[] = "   12    34    56   ";
	printf("%s\n", SpaceReview(string));
	printf("%s\n", string1);
	return 1;
}

/*
clear; gd Pointers2.c Pointers2Test.c -o Pointers2.out; ./Pointers2.out
*/
