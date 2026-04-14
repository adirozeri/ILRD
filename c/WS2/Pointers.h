#ifndef __POINTERS_H__
#define __POINTERS_H__

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

int Swap(int* a, int* b);
int CopyArray(int *src_array, int *dest_array, size_t size);
void PrintAddresses();

void SwapSizeT(size_t *a, size_t *b);

void SwapSizeTAstrix(size_t **a, size_t **b);

size_t StringLen(const char *s);

int StringCmp(const char *s1, const char *s2);

#endif
