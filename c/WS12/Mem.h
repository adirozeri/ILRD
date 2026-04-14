#ifndef __MEM_H__
#define __MEM_H__

#include <stddef.h> /*size_t*/

void* Memset(void* s, int c, size_t n);
void* Memcpy(void* dest, const void* src, size_t n);
void* Memmove(void* dest, const void* src, size_t n);

#endif /*__MEM_H__*/