/******************************************************************************
File: Heap.c
Name: Adir Ozeri
Date: 03-12-2025
Reviewer: Chen
******************************************************************************/
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc free*/
#include <string.h> /* memmove */
#include <stdio.h> /* printf */

#include "Heap.h"
#include "Vector.h"

#define FAILURE 1
#define SUCCESS 0

#define ELEMENT_SIZE (sizeof(size_t))
#define LEFTCHILD(x)  ((x) * 2 + 1)
#define RIGHTCHILD(x) ((x) * 2 + 2)
#define PARENT(x)     (((x) - 1) / 2)

#define MAX2(a,b) ((a) > (b) ? (a) : (b))

#define INITIAL_CAPACITY 4
struct Heap
{
	heap_cmp_t cmp;
	vector_t* vec;
};

static void Swap(heap_t* heap, size_t a, size_t b);
static void HeapifyUp(heap_t* heap, size_t index);
static void HeapifyDown(heap_t* heap, size_t index);
static void HeapifyUpHelper(heap_t* heap, size_t index);


heap_t* HeapCreate(heap_cmp_t cmp)
{
    heap_t* heap = NULL;

    assert(cmp);

    heap = malloc(sizeof(heap_t));
    if (NULL == heap)
    {
        return NULL;
    }

    heap->cmp = cmp;
    heap->vec = VectorCreate(ELEMENT_SIZE, INITIAL_CAPACITY);
    if (NULL == heap->vec)
    {
        free(heap);
        return NULL;
    }

    return heap;
}

void HeapDestroy(heap_t* heap)
{
    assert(heap);

    VectorDestroy(heap->vec);
    free(heap);
}

int HeapInsert(heap_t* heap, const void* data)
{
    assert(heap);
    if(FAILURE == VectorPushBack(heap->vec, &data))
    {
        return FAILURE;
    }
    
    HeapifyUp(heap, VectorSize(heap->vec)-1);
    
    return SUCCESS;
}

void* HeapPeek(const heap_t* heap)
{
    assert(heap);

    if (0 < VectorSize(heap->vec))
    {
        return *(void**)VectorGetAccess(heap->vec, 0);
    }

    return NULL;
}

void* HeapPop(heap_t* heap)
{
    size_t last_index = 0;
    void* return_value = NULL;
    
    assert(heap);
    
    if (0 < VectorSize(heap->vec))
    {
        last_index = VectorSize(heap->vec) - 1;
        return_value = *(void**)VectorGetAccess(heap->vec, 0);
        Swap(heap, 0, last_index);
        VectorPopBack(heap->vec);
        HeapifyDown(heap, 0);
    }

    return return_value;
}

int HeapIsEmpty(const heap_t* heap)
{
    assert(heap);

    return !VectorSize(heap->vec);
}

size_t HeapSize(const heap_t* heap)
{
    assert(heap);

    return VectorSize(heap->vec);
}

void* HeapRemove(heap_t* heap, heap_is_match_t is_match, void* param)
{
    void* to_remove = NULL;
    size_t size = 0;
    size_t i = 0;

    assert(heap);
    assert(is_match);

    size = VectorSize(heap->vec);

    while (i < size)
    {
        if (is_match(*(void**)VectorGetAccess(heap->vec, i), param))
        {
            to_remove = *(void**)VectorGetAccess(heap->vec, i);
            break;
        }        
        ++i;
    }

    if (i == size)
    {
        return NULL;
    }
/*     else if (i == size - 1)
    {
        VectorPopBack(heap->vec);
        return to_remove;
    } */

    Swap(heap, i, size-1);
    VectorPopBack(heap->vec);
    HeapifyUp(heap, i);
    HeapifyDown(heap,i);

    return to_remove;
}

static void HeapifyDown(heap_t* heap, size_t index)
{
    void* child_left = NULL;
    void* child_right = NULL;
    void* larger_child = NULL;
    size_t larger_child_index = 0;
    void* current = NULL;
    size_t size = 0;

    assert(heap);

    size = VectorSize(heap->vec);

    while (LEFTCHILD(index) < size)
    {
               
        current = *(void**)VectorGetAccess(heap->vec, index);
        child_left = *(void**)VectorGetAccess(heap->vec, LEFTCHILD(index));
        larger_child_index = LEFTCHILD(index);
        larger_child = child_left;
        
        if (RIGHTCHILD(index) < size)
        {
            child_right = *(void**)VectorGetAccess(heap->vec, RIGHTCHILD(index));
            if (heap->cmp(child_right, child_left) > 0)
            {
                larger_child_index = RIGHTCHILD(index);
                larger_child = child_right;
            }
        }

        if (heap->cmp(current, larger_child) < 0)
        {
            Swap(heap, index, larger_child_index);
            index = larger_child_index;
        }
        else
        {
            break;
        }
    }
}

static void HeapifyUp(heap_t* heap, size_t index)
{
    assert(heap);
    
    HeapifyUpHelper(heap, index);
}

static void HeapifyUpHelper(heap_t* heap, size_t index)
{
    void* parent_data = NULL;
    void* current_data = NULL;

    if (index == 0)
    {
        return ;
    }
   
    parent_data = *(void**)VectorGetAccess(heap->vec, PARENT(index));
    current_data = *(void**)VectorGetAccess(heap->vec, index);
    
    if (heap->cmp(parent_data, current_data) > 0)
    {
        return;
    }

    Swap(heap, PARENT(index), index);
    HeapifyUpHelper(heap, PARENT(index));
}


static void Swap(heap_t* heap, size_t a, size_t b)
{
    char buffer[sizeof(size_t)];
    void* a_element = VectorGetAccess(heap->vec, a);
    void* b_element = VectorGetAccess(heap->vec, b);
    
    memcpy(buffer, a_element, ELEMENT_SIZE);
    memcpy(a_element, b_element, ELEMENT_SIZE);
    memcpy(b_element, buffer, ELEMENT_SIZE);
}
