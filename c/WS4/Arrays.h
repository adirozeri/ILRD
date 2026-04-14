#ifndef __ARRAYS_H__
#define __ARRAYS_H__

#include <stddef.h>  /* size_t */
#include <stdio.h> /* printf() */
#include <stdlib.h> /* malloc() */
#include <assert.h> /* assert() */


void SumArray(int res[], const int *const matrix[], size_t row, size_t col);

int JosephusProblem(size_t num);

void PrintDataTypes();

int Environment(/*Fill in for yourselves*/);

#endif /* __ARRAYS_H__ */