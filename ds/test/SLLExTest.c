#include <string.h>
#include <stdio.h>
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <time.h>

#include "SLLEx.h"

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"
#define SUCCESS 0
#define FAILURE 1

int data[] = {20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0};

static node_t* CreateList(size_t list_size);
static void Destroy(node_t* head, node_t* tail);
static node_t* CreateListWithLoop(node_t** node, size_t loop_location);

static int TestIntersection(size_t list1_size, size_t list2_size, size_t intersection_location_on_list1);
static void TestIntersectionMany();
static int TestFlip(size_t list_size);
static void TestFlipMany();
static void TestLoop();
int main()
{

	TestIntersectionMany();
	TestFlipMany();
	TestLoop();
	
	
    return 0;
}
static void TestLoop()
{
	size_t test_failed = 0;
	node_t* tail = NULL;
	node_t* head = NULL;
	
	tail = CreateListWithLoop(&head, 1);
	test_failed += HasLoop(head) == 1 ? 0 : 1;
	Destroy(head, tail);
	
	tail = CreateListWithLoop(&head, 5);
	test_failed += HasLoop(head) == 1 ? 0 : 1;
	Destroy(head, tail);
	
	tail = CreateListWithLoop(&head, 8);
	test_failed += HasLoop(head) == 1 ? 0 : 1;
	Destroy(head, tail);  
	
	printf(MAGENTA "Started TestIntersectionMany \n" RESET);
	printf(test_failed ? RED   "Num of TestIntersectionMany cases failed: %ld\n" RESET : 
                          GREEN "All TestIntersectionMany Tests Passed!\n"        RESET, test_failed);

	
	
}
static int TestIntersection(size_t list1_size, size_t list2_size, size_t intersection_location_on_list1)
{
    node_t* head1 = CreateList(list1_size);
    node_t* head2 = CreateList(list2_size);
    
    node_t* interesection_node = NULL;
    node_t* tmp = NULL;
    node_t* tail2 = NULL;
    node_t* found_intersection = NULL;
    int result = 0;
        
    assert(intersection_location_on_list1 < list1_size);
    tmp = head2;
    while (tmp->next != NULL)
    {
        tmp = tmp->next;
    }
    tail2 = tmp;
    
    tmp = head1;
    while (intersection_location_on_list1 > 0)
    {
        tmp = tmp->next;
        --intersection_location_on_list1;
    }
    interesection_node = tmp;
    
    tail2->next = interesection_node;
    
    found_intersection = FindIntersection(head1, head2);
    result = (interesection_node == found_intersection) ? 0 : 1;

    Destroy(head2, tail2); 
    Destroy(head1, NULL); 
    
    return result;
}

static void TestIntersectionMany()
{
	size_t list1_size[] =                     {1,6,5,3,7,8,9,4,5,6};
	size_t list2_size[] =                     {2,3,5,6,4,4,8,1,2,6};
	size_t intersection_location_on_list1[] = {1,1,1,2,3,2,2,1,3,2};
	size_t sizes = 10;
	size_t i = 0;
	size_t test_size = 10;
	
	size_t test_failed = 0;
	
	printf(MAGENTA "Started TestIntersectionMany \n" RESET);
	for (i = 0; i < test_size; ++i)
	{	
		
		test_failed += TestIntersection(list1_size[i%sizes]+intersection_location_on_list1[i%sizes], list2_size[i&sizes], intersection_location_on_list1[i%sizes]);
	}
	printf(test_failed ? RED   "Num of TestIntersectionMany cases failed: %ld\n" RESET : 
                          GREEN "All TestIntersectionMany Tests Passed!\n"        RESET, test_failed);
}

static int TestFlip(size_t list_size)
{
	int is_test_failed = 0;
	size_t i = 0;
	node_t* tmp = NULL;
	node_t* head = CreateList(list_size);
	node_t* flip = NULL;
	flip = Flip(head);
		
	tmp = flip;
	for (i = 20 ; i > 20 - list_size ; --i)
	{	
		if (*(int*)tmp->data != (int)i)
		{
			is_test_failed = 1;
			break;
		}
		tmp = tmp->next;
	}
	Destroy(flip, NULL); 
	return is_test_failed;
}

static void TestFlipMany()
{
	size_t test_failed = 0;
	printf(MAGENTA "Started Flip \n" RESET);
	test_failed += TestFlip(1);
	test_failed += TestFlip(2);
	test_failed += TestFlip(10);
	printf(test_failed ? RED   "Num of Flip cases failed: %ld\n" RESET : 
                          GREEN "All Flip Tests Passed!\n"        RESET, test_failed);
}

static node_t* CreateList(size_t list_size)
{
	node_t* tmp = NULL;
	size_t i = 0;
	node_t* node = NULL;
		
	for (i=0; i < list_size; ++i)
	{
		node = malloc(sizeof(node_t));
		node->data = &data[i % 19];
		node->next = tmp;
		tmp = node;
	}
	return node;
}

static node_t* CreateListWithLoop(node_t** node, size_t loop_location)
{
	node_t* tmp = NULL;
	node_t* start_loop_node = NULL;
	node_t* last_node = NULL;
	size_t size = 10;
	size_t i = 0;
	node_t* node1 = NULL;
	for (i=0; i < size; ++i)
	{
		node1 = malloc(sizeof(node_t));
		if (i == 0)
		{
			last_node = node1;
		}
		node1->data = &data[i % 19];
		node1->next = tmp;
		tmp = node1;
		if (i == loop_location)
		{
			start_loop_node = node1;
		}
		
	}
	*node = tmp;
	last_node->next = start_loop_node;
	
	return last_node;
}

static void Destroy(node_t* head, node_t* tail)
{
    node_t* tmp1 = NULL;
    node_t* tmp2 = NULL;
    
    tmp1 = head;
    while (tmp1 != NULL && tmp1 != tail)
    {
        tmp2 = tmp1->next;
        free(tmp1);    
        tmp1 = tmp2;
    }
    
 
    if (tail != NULL)
    {
        free(tail);
    }
}

