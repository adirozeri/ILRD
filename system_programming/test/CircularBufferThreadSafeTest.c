
#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */
#include <stdlib.h>

#include "CircularBufferThreadSafe.h"


#define RESET_BUFFER(buffer) memset((buffer), 0, sizeof((buffer)));
#define INT_READ_FROM_BUFFER(b) *(int*)(&(b))

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))

#define SIZE_MAX ((size_t)-1)
						

void TestTS_CBufferCreate()
{
	size_t failed_tests = 0;
	th_cbuffer_t* cbuffer = NULL;
	TEST_START(TestTS_CBufferCreate);
	cbuffer = TS_CBufferCreate(SIZE_MAX);
	if (cbuffer != NULL)
	{
		TS_CBufferDestroy(cbuffer);
		++failed_tests;
	}
	TEST_RESULT(TestTS_CBufferCreate, failed_tests);		
}

void TestReadWrite()
{
	th_cbuffer_t* cbuffer = NULL;
	size_t i = 0;
	size_t failed_tests = 0;
	int b = 0x00ffffff;
	int c=0xffffffff;
	int* buffer = &b;
	int a[10] = {1,2,3,4,5,6,7,8,9,10};
	size_t array_size = 3;
	size_t element_size = 4;
	
	TEST_START(TestReadWrite);

	cbuffer = TS_CBufferCreate(element_size * array_size - 2);
	for (i = 0; i < 10; ++i)
	{
		TS_CBufferWrite(cbuffer, &a[i], element_size);
		TS_CBufferRead(cbuffer, buffer, element_size );
		if (*buffer != a[i])
		{
			++failed_tests;
			printf("%d\n", *buffer);
		}
		*buffer = 999;
		
	}
	/*check capacity = 0 */
/* 	TS_CBufferDestroy(cbuffer);
	cbuffer = TS_CBufferCreate(0);
	TS_CBufferWrite(cbuffer, &a[0], element_size);
	TS_CBufferRead(cbuffer, buffer, element_size ); */
	
	/*writing and reading nbytes more than free space*/
	
	c = 0xffffffff;
	b = 0x00ffffff;
	TS_CBufferDestroy(cbuffer);
	cbuffer = TS_CBufferCreate(3);
	TS_CBufferWrite(cbuffer, &c, TS_CBufferFreeSpace(cbuffer)+1);
	TS_CBufferRead(cbuffer, buffer, TS_CBufferFreeSpace(cbuffer)+1 );
	if (*buffer != 0xffffff)
	{
		printf("writing and reading nbytes more than free space FAILED\n");
		++failed_tests;
	}
	
	/*writing to a full buffer*/
	b = 0xffffffff;
	c = 0xffffffff;
	TS_CBufferDestroy(cbuffer);
	cbuffer = TS_CBufferCreate(4);
	TS_CBufferWrite(cbuffer, &c, TS_CBufferFreeSpace(cbuffer)+1);
	c = 0;
	TS_CBufferWrite(cbuffer, &c, TS_CBufferFreeSpace(cbuffer)+1);
	TS_CBufferRead(cbuffer, buffer, TS_CBufferFreeSpace(cbuffer)+1 );
	if (*buffer != (int)0xffffffff)
	{
		printf("writing and reading nbytes more than free space FAILED");
		++failed_tests;
	}
	TEST_RESULT(TestReadWrite, failed_tests);
	TS_CBufferDestroy(cbuffer);
}

int main()
{
	TestReadWrite();
	TestTS_CBufferCreate();
	return 0;
}