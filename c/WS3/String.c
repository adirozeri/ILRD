#include "String.h"
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>


static int CheckCaseInsensitiveEquality(char ch1, char ch2)
{

    if (ch1 >= 'A' && ch1 <= 'Z')
        ch1 = ch1 + 32;


    if (ch2 >= 'A' && ch2 <= 'Z')
        ch2 = ch2 + 32;

    return ch1 == ch2;
}

size_t StrLen(const char *str)
{
	const char *runner;
	assert(NULL != str);
	
	runner = str;
	while ('\0' != *runner)
	{
		++runner;
	}
	return runner - str;
	
	
}
int StrCmp(const char *str1, const char *str2)
{
	assert(NULL != str1);
	assert(NULL != str2);
	
	while ( '\0' != *str1 && *str1 == *str2)
	{
		++str1;
		++str2;
	}
	return *str1 - *str2;
	
}

char *StrCpy(char *dest, const char *src)
{
	char *dest_start;
	assert(NULL != dest);
	assert(NULL != src);
	
	dest_start = dest;
	
	while ( '\0' != *src)
	{

		*dest = *src;
		++dest;
		++src;
	}
	*dest = '\0';
	
	return dest_start;
}
/*char *StrNCpy(char *dest, const char *src, size_t n_bytes)*/
char *StrNCpy(char dest[], const char *src, size_t dest_size)
{

	char *dest_start = dest;
	size_t i;
	
	assert(NULL != dest);
	assert(NULL != src);

	i = 0;
	while ('\0' != *src && i < dest_size)
	{

		dest[i] = *src;
		++src;
		++i;
	}

	while (i < dest_size)
	{
		dest[i] = '\0';
		++i;
	}
	
	return dest_start;
}

int StrNCmp(const char *str1, const char *str2, size_t n_bytes)
{
	size_t i;
	
	assert(NULL != str1);
	assert(NULL != str2);
	
	i = 1;
		
	while (*str1 != '\0' && *str1 == *str2 && i <= n_bytes)
	{
		++str1;
		++str2;
		++i;
	}
	
	return *str1 - *str2;
}

int StrCaseCmp(const char *str1, const char *str2)
{
	assert(NULL != str1);
	assert(NULL != str2);
	
	while ( ('\0' != *str1) && CheckCaseInsensitiveEquality(*str1, *str2))
	{
		++str1;
		++str2;
	}
	return *str1 - *str2;
}
char *StrChr(const char *str, int ch)
{
	assert(NULL != str);
	
	while (*str != '\0' && *str != ch)
	{
		++str;
	}

	return (char *)str;
	
}

char *StrDup(const char *str)
{
	size_t str_size, i;
	char *new_str;
	char *new_str_start;
	
	assert(NULL != str);
	
	str_size = StrLen(str) + 1;
	
	new_str = malloc(str_size);
	new_str_start = new_str;
	
	assert(NULL != new_str);
	
	i=0;
	while (i < str_size)
	{
		*new_str = *str;
		++str;
		++new_str;
		++i;
	}
	
	return new_str_start;
}

char *StrCat(char *dest, const char *src)
{
	return StrNCat(dest, src, SIZE_MAX - 1);
}

char *StrNCat(char *dest, const char *src, size_t n_bytes)
{
	char *dest_start;


	assert(NULL != src);
	assert(NULL != dest);
	
	dest_start = dest;
	
	while ('\0' != *dest)
	{
		++dest;
	}
	
	while ('\0' != *src && 0 < n_bytes)
	{
		*dest = *src;
		++dest;
		++src;
		--n_bytes;
	}
	
	*dest = '\0';
	
	return dest_start;
}

char *StrStr(const char *haystack, const char *needle)
{
	size_t needle_size;
	char *tmp_needle;
	if (*needle == '\0')
	{
		return (char *)haystack;
	}
	
	needle_size = StrLen(needle);

	while ('\0' != *haystack)
	{
		tmp_needle = (char *)needle;
		if (0 == StrNCmp(haystack, tmp_needle, needle_size))
		{
		 	return (char *)haystack;
		}
		++haystack;
	}
	return '\0';
}

static size_t IsCharInString(const char ch, const char* str)
{
	while (*str != '\0' && *str != ch)
	{
		++str;
	}
	return *str == '\0' ? 0 : 1 ;
}

size_t StrSpn(const char *str, const char *accept)
{
	size_t count;
	while(*str != '\0' && IsCharInString(*str, accept))
	{
		++str;
		++count;
	}
	
	return count;
}
/*

char *StrTok(char *str, const char *delim)
{
}

*/
