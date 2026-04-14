#ifndef __STRING_H__
#define __STRING_H__

#include <stddef.h>


size_t StrLen(const char *str);
int StrCmp(const char *str1, const char *str2);
char *StrCpy(char *dest, const char *src);
int StrNCmp(const char *str1, const char *str2, size_t n_bytes);
int StrCaseCmp(const char *str1, const char *str2);
char *StrDup(const char *str);
char *StrNCat(char *dest, const char *src, size_t n_bytes);
size_t StrSpn(const char *str, const char *accept);

char *StrNCpy(char dest[], const char *src, size_t dest_size);
char *StrChr(const char *str, int ch);
char *StrCat(char *dest, const char *src);
char *StrStr(const char *haystack, const char *needle);

char *StrTok(char *str, const char *delim);

#endif
