/******************************************************************************
File: Stack.c
Name: Adir Ozeri
Date: 12-10-2025
Reviewer: Chaya Teitelbaum
******************************************************************************/
#include <assert.h> /* assert() */
#include <stdlib.h> /* malloc() */

#include "Stack.h"

struct Stack
{
	size_t element_size;
	size_t capacity;
	size_t stack_size;
	char* arr;
};

stack_t* StackCreate(size_t stack_capacity, size_t element_size)
{
	stack_t* stack = (stack_t*)malloc(sizeof(stack_t) + stack_capacity * element_size);	
	if (NULL == stack)
    {
        return NULL;
    }
	
	stack->element_size = element_size;
	stack->capacity = stack_capacity;
	stack->stack_size = 0;
	stack->arr = (char*)stack + sizeof(stack_t) ;
	
	return stack;
}

void StackPushElement(const void* data, stack_t* stack)
{
	size_t i = 0;
	
	assert(NULL != stack);
	assert(stack->capacity != stack->stack_size);
	assert(NULL != data);
	
	for (i = 0; i < stack->element_size; i++)
	{
		*(stack->arr + (stack->stack_size*stack->element_size + i)) = *((char*)data + i);
	}
	++(stack->stack_size);
}

void StackPopElement(stack_t* stack)
{
	assert(NULL != stack);
	assert(1 != StackIsEmpty(stack));
	
	--(stack->stack_size);
}

void* StackPeek(const stack_t* stack)
{
	assert(NULL != stack);
	assert(1 != StackIsEmpty(stack));
	
	return stack->arr + ((stack->stack_size - 1) * stack->element_size);
}

int StackIsEmpty(const stack_t* stack)
{
	assert(NULL != stack);
	
	return 0 == stack->stack_size;
}

size_t StackCount(const stack_t* stack)
{
	assert(NULL != stack);

	return stack->stack_size;
}

void StackDestroy(stack_t* stack)
{
	assert(NULL != stack);
	free(stack);
}

size_t StackGetCapacity(const stack_t* stack)
{
	assert(NULL != stack);
	
	return stack->capacity;
}
