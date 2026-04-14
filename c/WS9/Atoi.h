#ifndef __ATOI_H__
#define __ATOI_H__

#include <stddef.h> /*size_t*/
#include <errno.h> /*errno*/

char *ItoaBase10(const int value, char* out_str);
int AtoiBase10(const char *nptr);

int Atoi(const char *nptr, const size_t base); 
char *Itoa(int value, char * str, int base );

void OnlyInFirstTwoArray(const char array[], const char white_list[], const char black_list[], const size_t a_size, const size_t w_size, const size_t b_size);

int IsLittleEndian();

int IsLittleEndianMacro();

#endif /*__ATOI_H__*/