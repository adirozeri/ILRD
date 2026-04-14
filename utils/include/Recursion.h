#ifndef __RECURSION_H__
#define __RECURSION_H__

#include <stddef.h> /* size_t */
#include "Stack.h" /* Stack */

typedef struct Node{
	int data;
	struct Node* next;	
}node_t;

int RecursiveFibonacci(int element_index);

int IterativeFibonacci(int element_index);

node_t* RecursiveFlipList(node_t* node);

stack_t* RecursiveSortStack(stack_t* stack);

size_t RecursiveStrLen(const char* str);

int RecursiveStrCmp(const char* str1, const char* str2);

char* RecursiveStrCpy(char* dest, const char* src);

char* RecursiveStrCat(char* dest, const char* src);

char* RecursiveStrStr(const char* haystack, const char* needle);

#endif /* __RECURSION_H__ */