#ifndef __STRUCTS_H__
#define __STRUCTS_H__
#include "Atoi.h"

#include <stdio.h> /*printf*/
#include <stddef.h> /*size_t*/
#include <stdlib.h> /*alloc, realloc*/

/* For more status types
typedef enum{
    SUCCESS = 0;
    FAILURE = 1;
    BAD_ALLOC =2 ;
    
}status_t; 
*/

typedef struct Element elem_t;

typedef int (*add_t)(elem_t* element, int num);      
typedef void (*print_t)(const elem_t* element);
typedef void (*delete_t)(elem_t* element);

typedef struct {
	add_t Add;
	print_t Print;
	delete_t Delete;
}elem_func_t;

struct Element {
	void* val;
	elem_func_t* funcs;
};


int InitInt(int val, elem_t* element);
int InitFloat(float val, elem_t* element);
int InitString(const char* val, elem_t* element);

void PrintAll(const elem_t* arr, size_t size);
int AddAll(elem_t* arr, size_t size, int addition);
int DeleteAll(elem_t* arr, size_t size);

#endif /*__STRUCTS_H__*/


