
/******************************************************************************
File: SLLEx.c
Name: Adir Ozeri
Date: 21-10-2025
Reviewer: Roi Calderon
******************************************************************************/

#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */

#include "SLLEx.h"

#define SUCCESS 0
#define FAILURE 1
#define TRUE 1

node_t *Flip(node_t* head)
{
	node_t* tmp1 = NULL;
	node_t* tmp2 = NULL;
	
	assert(NULL != head);
	
	if (head->next == NULL)
	{
		return head;
	}
	tmp1 = head->next;
	head->next = NULL;
	tmp2 = tmp1->next;
	while (NULL != tmp1)
	{
		tmp1->next = head;
		
		head = tmp1;
		tmp1 = tmp2;
		if (tmp2 != NULL)
		{
			tmp2 = tmp2->next;
		}
	}

	return head;
}

int HasLoop(const node_t* head)
{
	
	node_t* slow = (node_t*)head;
	node_t* fast = (node_t*)head->next->next;
	
	assert(NULL != head);
	
	while ((NULL != fast) && (NULL != fast->next) && (slow != fast))
	{
		slow = slow->next;
		fast = fast->next->next;
	}
	return fast == slow;
}

node_t* FindIntersection( node_t* head1,  node_t* head2)
{
	size_t count1 = 0;
	size_t count2 = 0;
	size_t small = 0;
	size_t big = 0;
	size_t diff = 0;
	node_t* head_big = NULL;
	node_t* head_small = NULL;
	
	node_t* tmp;
	
	tmp = head1;
	while (tmp != NULL)
	{
		tmp = tmp->next;
		++count1;
	}
	
	
	tmp = head2;
	while (tmp != NULL)
	{
		tmp = tmp->next;
		++count2;
	}
	
	
	if (count1 < count2)
	{
		small = count1;
		big = count2;
		head_big = head2;
		head_small = head1;
	}
	else
	{
		small = count2;
		big = count1;
		head_big = head1;
		head_small = head2;
	}
	
	diff = big - small;
	tmp = head_big;
	while (diff > 0)
	{
		tmp = tmp->next;
		--diff;
	}
	
	while (tmp != NULL)
	{
		if (tmp == head_small)
		{
			return tmp;
		}
		tmp = tmp->next;
		head_small = head_small->next;
	}
	
	return tmp;
}