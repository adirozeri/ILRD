#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "Mem.h"

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define RESET "\033[0m"

#define TEST_AMOUNT 4

#define TRUE 0
#define FALSE 1

void MemsetTest()
{
	size_t compare_result = 1;
	char memset_str[100];
	char Memset_str[100];
	size_t m_sizet;
	size_t M_sizet;
	int c_rand;
	size_t n_rand;
	size_t string_failed;
	size_t int_failed;
	
	size_t k = 0;
	char* s[TEST_AMOUNT] = {"12345", "abcdef", "", "11111111111111111111111111111111111111111"};
	char c[TEST_AMOUNT] = {'.', '$', ']', (char)222};
	int n[TEST_AMOUNT] = {4, 5, 33, 2};
	int offset[TEST_AMOUNT] = {5, 6, 7, 8};
	string_failed = 0;

	printf("MemsetTest Started\n");
	for (k = 0; k < 1; ++k)
	{
		strcpy(Memset_str, s[k]);
		Memset(Memset_str + offset[k], c[k], n[k]);
		
		strcpy(memset_str, s[k]);
		memset(memset_str + offset[k], c[k], n[k]);
		compare_result = memcmp(memset_str, Memset_str, strlen(s[k]));
		string_failed += compare_result;
		*Memset_str = '\0';
		*memset_str = '\0';
	}
	
	int_failed = 0;
	for (k = 0; k < 55; ++k)
	{ 
		srand(k+1);
		M_sizet = rand();
		m_sizet = M_sizet;
		
		srand(k);
		c_rand = rand() % 127;
		n_rand = rand() % 8;
		
		Memset(&M_sizet, c_rand, n_rand);
		memset(&m_sizet, c_rand, n_rand);
		
		compare_result = !(M_sizet == m_sizet);
		int_failed += compare_result;
	}
	printf(string_failed ? RED "Num of string cases failed: %ld\n" RESET : GREEN "All string Tests Passed!\n" RESET, string_failed );
	printf(int_failed ? RED "Num of int cases failed: %ld\n" RESET : GREEN "All int Tests Passed!\n" RESET, int_failed );
	printf("MemsetTest Done\n");
}

void MemcpyTest()
{
	int source_offset, n;	
	size_t faild_test_count = 0;
	size_t k = 0;
	
	int dest_size = 0;
	int source_size = 0;
	char dest_test[] = "1234567890123456789012345678901234567890";
	char dest_check[] = "1234567890123456789012345678901234567890";
	static char source[] = "abcdefghijklmnopqrstuvwxyz";
	
	dest_size = strlen(dest_test);
	source_size = strlen(source);
	printf("MemcpyTest started\n");
	for (k = 0; k < 999; ++k)
	{
		srand(k);
		
		source_offset = rand() % source_size;
		n = rand() % (source_size - source_offset);
				
		Memcpy(dest_test, source + source_offset , n);
		memcpy(dest_check, source + source_offset , n);
				
		faild_test_count += 0 == (size_t)memcmp(dest_test, dest_check, dest_size) ? 0 : 1;
	}
	printf(faild_test_count ? RED "Num of string cases failed: %ld\n" RESET : GREEN "All string Tests Passed!\n" RESET, faild_test_count );
	
	printf("MemcpyTest Done\n");
}

void MemmoveTest()
{
	int offset, n, source_size;	
	size_t faild_test_count = 0;
	size_t k = 0;
	
	int dest_size = 0;
	char dest_test[] = "1234567890123456789012345678901234567890";
	char dest_check[] = "1234567890123456789012345678901234567890";
	char source[] = "abcdefghijklmnopqrstuvwxyz";
	
	dest_size = strlen(dest_test);
	source_size = strlen(source);
	
	printf("MemmoveTest started\n");
	for (k = 0; k < 999; ++k)
	{
		srand(k);
		
		offset = rand() % source_size;
		n = rand() % (source_size - offset);
				
		Memmove(dest_test + offset, source + offset , n);
		memmove(dest_check + offset, source + offset , n);
				
		faild_test_count += 0 == (size_t)memcmp(dest_test, dest_check, dest_size) ? 0 : 1;
	}
	printf(faild_test_count ? RED "Num of string cases failed: %ld\n" RESET : GREEN "All string Tests Passed!\n" RESET, faild_test_count );
	
	printf("MemmoveTest Done\n");
}

int main()
{ 
	MemsetTest();
	MemcpyTest();
    MemmoveTest();
	
	return 1;
}
