#include <stdio.h>

/******************************************************************************
File: Vector.c
Name: Adir Ozeri
Date: 15-10-2025
Reviewer: 
******************************************************************************/
#include <assert.h> /* assert() */
#include <stdlib.h> /* malloc() */
#include <string.h> /* memcpy() */
#include "Vector.h"

#define SUCCESS 0
#define FAILURE 1

#define MIN_CAPACITY (1)
#define MAX2(a,b) ((a) > (b) ? (a) : (b))

#define CAPACITY_TH 2
#define TH_TO_TEST_IF_TO_SHRINK 0.25

static int IsVectorFull(vector_t* vector);
static int Resize(vector_t* vector, size_t new_space);

struct Vector
{
	size_t capacity;
	size_t size;
	size_t element_size;
	char* arr;
};

vector_t* VectorCreate(size_t element_size, size_t initial_capacity)
{
    vector_t* vector;
    
    vector = (vector_t*)malloc(sizeof(vector_t));
    if (NULL == vector)
    {
        return NULL;
    }
    
    vector->arr = (char*)malloc(element_size * initial_capacity);
    if (NULL == vector->arr)
    {
        free(vector);
        return NULL;
    }
    
    vector->capacity = initial_capacity;
    vector->size = 0;
    vector->element_size = element_size;

    return vector;
}

int VectorPushBack(vector_t* vector, const void* element)
{

    assert(NULL != vector);
    assert(NULL != element);
    	
    if (IsVectorFull(vector))
    {
		if (FAILURE == Resize(vector, CAPACITY_TH * vector->capacity))
		{
			return FAILURE;
		}
		vector->capacity = CAPACITY_TH * vector->capacity;
    }
    
    memmove(vector->arr + vector->size * vector->element_size, element, vector->element_size);
    ++vector->size;
	
    return SUCCESS;
}

void* VectorGetAccess(vector_t* vector, size_t index)
{
	assert(NULL != vector);
	
	assert(index <= vector->size);
	
	return (void*)(vector->arr + index*vector->element_size);
}

int VectorSafePopBack(vector_t* vector)
{
	assert(NULL != vector);
	
	assert(0 != VectorSize(vector));
	
	--(vector->size);

	return SUCCESS;
}

int VectorPopBack(vector_t* vector)
{
	size_t new_capacity = 0;
    assert(NULL != vector);
    
    assert(0 != vector->size);
    
    --vector->size;

	if (vector->size < TH_TO_TEST_IF_TO_SHRINK * vector->capacity)
	{
		new_capacity = MAX2((vector->size * CAPACITY_TH), MIN_CAPACITY);
		if (new_capacity < vector->capacity)
        {
            if (FAILURE == Resize(vector, new_capacity)) 
            {
                return FAILURE; 
            }
            
            vector->capacity = new_capacity;
        }
	} 
    return SUCCESS;
}

size_t VectorSize(const vector_t* vector)
{
	assert(NULL != vector);
	
	return vector->size;
}

size_t VectorCapacity(const vector_t* vector)
{
	assert(NULL != vector);
	return vector->capacity;
}

int VectorReserve(vector_t* vector, size_t new_capacity)
{	
	assert(NULL != vector);
	assert(vector->capacity < new_capacity);
	if (FAILURE == Resize(vector, new_capacity))
	{
		return FAILURE;
	}
	vector->capacity = new_capacity;
	
	return SUCCESS;
}

int VectorShrink(vector_t* vector)
{  
	size_t new_capacity = 0;
    assert(NULL != vector);
    if (vector->size < TH_TO_TEST_IF_TO_SHRINK*vector->capacity && TH_TO_TEST_IF_TO_SHRINK*vector->capacity != 0)
	{
		
		new_capacity = vector->size * CAPACITY_TH;
		if (FAILURE == Resize(vector, new_capacity))
		{
			return FAILURE;
		}
		
		vector->capacity = new_capacity;
	}
	
    return SUCCESS;
}

void VectorDestroy(vector_t* vector)
{
	assert(NULL != vector);
	free(vector->arr);
	vector->arr = NULL;
	free(vector);
}

static int Resize(vector_t* vector, size_t new_space)
{
    char* new_arr = NULL;
	assert(NULL != vector);

	new_arr = realloc(vector->arr, new_space * vector->element_size);
	if (NULL == new_arr)
	{
		return FAILURE;
	}
	
	vector->arr = new_arr;
	return SUCCESS;
}

static int IsVectorFull(vector_t* vector)
{
	assert(NULL != vector);
	return vector->size == vector->capacity;
}