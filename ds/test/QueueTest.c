#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */

#include "Queue.h"


#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))
							
void TestEnqueueDequeue();
int main()
{
	 
    TestEnqueueDequeue();
	return 1;
}

void TestEnqueueDequeue()
{
	queue_t* q = QueueCreate();
	size_t i = 0;
	size_t enqueue_size = 6;
	
	size_t p[10] = {0,1,2,3,4,5,6,7,8,9};
	
	size_t failed_tests = 0;
	
	
	TEST_START(TestEnqueueDequeue)
	
	for (i = 0; i < enqueue_size; ++i)
	{
		if (QueueEnqueue(q, &p[i]))
		{
			printf("QueueEnqueue has failed");
			failed_tests = 1;
		}
	}
	
	if (QueueCount(q) != enqueue_size)
	{
		printf("QueueEnqueue has failed");
		failed_tests = 1;
	}
	
	for (i = 0; i < enqueue_size; ++i)
	{
		if (*(size_t*)QueuePeek(q) != p[i])
		{
			printf("wrong insert %lu\n", i);
			failed_tests = 1;
		}
		QueueDequeue(q);
	}
	
	if (QueueCount(q) != 0)
	{
		printf("QueueEnqueue has failed");
		failed_tests = 1;
	}
	
	QueueDestroy(q);
	
	printf(failed_tests ? RED   "Num of TestEnqueueDequeue cases failed: %ld\n" RESET : 
                          GREEN "All TestEnqueueDequeue Tests Passed!\n"        RESET, failed_tests);
	
	
}