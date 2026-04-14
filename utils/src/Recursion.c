/******************************************************************************
File: Recursion.c
Name: Adir Ozeri
Date: 28-11-2025
Reviewer: Yehuda
******************************************************************************/
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */
#include <string.h> /* memmove */
#include <stdio.h> /* printf */

#include "Recursion.h"
#include "Stack.h"

static void StackPushToPlace(stack_t* stack, int element);
static void StackPopRecursively(stack_t* stack);
static int RecursiveStrNCmp(const char* str1, const char* str2, size_t n);

int RecursiveFibonacci(int element_index)
{
    assert(element_index > -1);
    if (element_index == 0)
    {
        return 0;
    }
    
    if (element_index == 1)
    {
        return 1;
    }

    return RecursiveFibonacci(element_index - 1) + RecursiveFibonacci(element_index -2);
}

int IterativeFibonacci(int element_index)
{
    size_t i = 0;

    int prev = 0;
    int curr = 1;
    int next = 0;

    for (i = 0; i < (size_t)element_index; i++)
    {
        prev = curr;
        curr = next;
        next = curr + prev;
    }

    return next;
}

node_t* RecursiveFlipList(node_t* node)
{
    node_t* new_head = NULL;
    
    if (NULL == node || NULL == node->next)
    {
        return node;
    }
    
    new_head = RecursiveFlipList(node->next);
    node->next->next = node;
    node->next = NULL;
    
    return new_head;
}


stack_t* RecursiveSortStack(stack_t* stack)
{
    StackPopRecursively(stack);
    return stack;
}

size_t RecursiveStrLen(const char* str)
{
    if ('\0' == *str)
    {
        return 0;
    }
    return RecursiveStrLen(str + 1) + 1;
}

int RecursiveStrCmp(const char* str1, const char* str2)
{

    if ('\0' == *str2 || '\0' == *str1 || *str1 != *str2)
    {
        return *str1 - *str2;
    }
    return RecursiveStrCmp(str1 + 1, str2 + 1);
}



char* RecursiveStrCpy(char* dest, const char* src)
{
    if('\0' == *src)
    {
        *dest = *src;
        return;
    }

    RecursiveStrCpy(dest + 1, src + 1);
    *dest = *src;

    return dest;
    
}

char* RecursiveStrCat(char* dest, const char* src)
{
    if('\0' == *dest)
    {
        RecursiveStrCpy(dest, src);
        return;
    }

    RecursiveStrCat(dest + 1, src);
    return dest;
}

char* RecursiveStrStr(const char* haystack, const char* needle)
{
    char* start = NULL;

    if (*needle == '\0')
    {
        return (char*)haystack;
    }
    
    if (*haystack == '\0')
    {
        return NULL;
    }

    if (*haystack == *needle)
    {
        start = (char*)haystack;
        if (RecursiveStrNCmp(haystack + 1, needle + 1, strlen(needle + 1)) == 0)
        {
            return start;
        }
        
    }
    start = RecursiveStrStr(haystack + 1, needle);
    return start;

}



static void StackPopRecursively(stack_t* stack)
{
    int val;

    if (1 >= StackCount(stack) )
    {
        return;
    }

    val = *(int*)StackPeek(stack);    StackPopElement(stack);
    StackPopRecursively(stack);
    StackPushToPlace(stack, val);
    return;
}


static void StackPushToPlace(stack_t* stack, int element)
{
    int tmp;

    if (StackIsEmpty(stack) || *(int*)StackPeek(stack) >= element)
    {
        StackPushElement(&element, stack);
        return;
    }

    tmp = *(int*)StackPeek(stack);    StackPopElement(stack);
    StackPushToPlace(stack, element);
    StackPushElement(&tmp, stack);
    
    return;
}

static int RecursiveStrNCmp(const char* str1, const char* str2, size_t n)
{
    if (0 == n)
    {
        return 0;
    }
    
    if (('\0' == *str2) || ('\0' == *str1) || (*str1 != *str2))
    {
        return *str1 - *str2;
    }
    return RecursiveStrNCmp(str1 + 1, str2 + 1, n - 1);
}