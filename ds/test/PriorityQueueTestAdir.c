#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */


#include "PriorityQueue.h"
#include "DLL.h"


#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))
							
static int compare_func(const void* data1, const void* data2)
{
	return *(int*)data2-*(int*)data1;
}

static int matcher(const void* data, void* param)
{
	return *(int*)data == *(int*)param;
}


int main()
{
	size_t i = 0;
	void* data_from_erase;
	int data_to_earse_that_not_in_queue = 10;
	
	int data[10] = {0,1,3,2,4,5,6,5,9,8};
	pqueue_t* pq = PriorityQueueCreate(&compare_func);
	for (i = 0; i< 10; ++i)
	{
		PriorityQueueEnqueue(pq, &data[i]);
		
	}
	while (!PriorityQueueIsEmpty(pq))
	{
		printf("%d\n", *(int*)PriorityQueuePeek(pq));
		printf("size is: %ld\n", PriorityQueueSize(pq));
		PriorityQueueDequeue(pq);	
	}
	for (i = 0; i< 10; ++i)
	{
		PriorityQueueEnqueue(pq, &data[i]);
		
	}
	
	printf("=========================\n");
	printf("size is: %ld\nClearing all\n", PriorityQueueSize(pq));
	PriorityQueueClear(pq);
	printf("size is: %ld\n", PriorityQueueSize(pq));
	printf("=========================\n");
	
	for (i = 0; i< 10; ++i)
	{
		PriorityQueueEnqueue(pq, &data[i]);
		
	}
	
	data_from_erase = PriorityQueueErase(pq, matcher, &data[2]);
	if (data_from_erase != NULL)
	{
		printf("data_from_erase = %d\n", *(int*)data_from_erase);
	}
	else
	{
		printf("erase returned null for = %d\n", data[2]);
		
	}
	
	data_from_erase = PriorityQueueErase(pq, matcher, &data_to_earse_that_not_in_queue);
	if (data_from_erase != NULL)
	{
		printf("data_from_erase = %d\n", *(int*)data_from_erase);
	}
	else
	{
		printf("erase returned null for = %d\n", data_to_earse_that_not_in_queue);
		
	}
	
    PriorityQueueDestroy(pq);
	return 1;
}
