/********************************
File: Mem.c
Name: Adir Ozeri
Date: 02-10-2025
Reviewer: Roi Calderon
**********************************/

#include "Mem.h"

#define WORD_SIZE sizeof(size_t)

static void* SetBytes(char *s, int c, size_t n);
static void* SetWords(size_t *s, size_t word, size_t n);
static size_t CreateWord(int c);

void* Memset(void *s, int c, size_t n)
{
	void* start = s;
	size_t start_offset = 0;
	size_t word_count = 0;
	size_t end_offset = 0;
	size_t word = 0;
	
	if (0 == n )
    {
        return start;
    }
	
	
	word = CreateWord(c);

	start_offset = (WORD_SIZE - ((size_t)s % WORD_SIZE)) % WORD_SIZE;
	
	if (start_offset > n)
	{
		start_offset = n;
	}
	word_count = (n - start_offset) / WORD_SIZE;
	end_offset = (n - start_offset) % WORD_SIZE;
	
	
	s = SetBytes((char*)s, c, start_offset);
	s = SetWords((size_t*)s, word, word_count);
	SetBytes((char*)s, c, end_offset);
	
	return start;
}

void* Memcpy(void* dest, const void* src, size_t n)
{
	char* dest_c_p = NULL;
	const char* src_c_p = NULL;
	size_t* dest_t_p = NULL;
	const size_t* src_t_p = NULL;
	size_t start_offset = 0;
	size_t word_count = 0;
	size_t end_offset = 0;
	void* start = dest;
	size_t k = 0;
	
	if (0 == n)
    {
        return start;
    }

	dest_c_p = (char*)dest;
	src_c_p = (const char*)src;
	
	start_offset = (WORD_SIZE - ((size_t)src % WORD_SIZE)) % WORD_SIZE;
	
	if (start_offset > n)
	{
		start_offset = n;
	}
	word_count = (n - start_offset) / WORD_SIZE;
	end_offset = (n - start_offset) % WORD_SIZE;
	
	for (k = 0; k < start_offset; k++)
	{
		dest_c_p = SetBytes(dest_c_p, *src_c_p, 1);
		++src_c_p;
	}
	
	dest_t_p = (size_t*)dest_c_p;
	src_t_p = (const size_t*)src_c_p;
	for (k = 0; k < word_count; k++)
	{
		dest_t_p = SetWords(dest_t_p, *src_t_p, 1);
		++src_t_p;	
	}
	
	dest_c_p= (char*)dest_t_p;
	src_c_p = (const char*)src_t_p;
	for (k = 0; k < end_offset; k++)
	{
		dest_c_p = SetBytes(dest_c_p, *src_c_p, 1);
		++src_c_p;
	}
	
	return start;
}

void* Memmove(void* dest, const void* src, size_t n)
{
    char* dest_c_p;
    const char* src_c_p;
    size_t* dest_t_p;
    const size_t* src_t_p;
    size_t start_offset = 0;
    size_t word_count = 0;
    size_t end_offset = 0;
    void* start = dest;
    size_t k = 0;
    
    if (0 == n || dest == src)
    {
        return start;
    }
    
    dest_c_p = (char*)dest;
    src_c_p = (const char*)src;
    
    if (dest_c_p > src_c_p && dest_c_p < src_c_p + n)
    {
        dest_c_p = dest_c_p + n;
        src_c_p = src_c_p + n;
        
		end_offset = ((size_t)src_c_p % WORD_SIZE);
        
        if (end_offset > n)
        {
            end_offset = n;
        }
        word_count = (n - end_offset) / WORD_SIZE;
        start_offset = (n - end_offset) % WORD_SIZE;
        
		for (k = 0; k < end_offset; ++k)
		{
			--dest_c_p;
			--src_c_p;
			SetBytes(dest_c_p, *src_c_p, 1);
		}
        
		dest_t_p = (size_t*)dest_c_p;
		src_t_p = (const size_t*)src_c_p;
		for (k = 0; k < word_count; ++k)
		{
			--dest_t_p;
			--src_t_p;
			SetWords(dest_t_p, *src_t_p, 1);
			
		}
        
        dest_c_p = (char*)dest_t_p;
        src_c_p = (const char*)src_t_p;
		for (k = 0; k < start_offset; ++k)
		{
			--dest_c_p;
			--src_c_p;
			SetBytes(dest_c_p, *src_c_p, 1);
		}
    }
    else
    {
        Memcpy(dest, src, n);
    }
    
    return start;
}

/*replaces n bytes from location s with c byte. byte by byte*/
static void* SetBytes(char* s, int c, size_t n)
{
	size_t k = 0;
	
	for (k = 0; k < n; ++k)
	{
	
		*s = (unsigned char)c;
		++s;
	}
	return (void*)s;
}

/*replaces n words from location s with word. word by word.*/
static void* SetWords(size_t *s, size_t word, size_t n)
{
	size_t k = 0;

	
	for (k = 0; k < n; ++k)
	{
		*s = word;
		++s;
	}
	return (void*)s;
}

/*create a word(size_t) size word filled with c byte*/
static size_t CreateWord(int c)
{
    size_t word = (unsigned char)c;
    size_t i;
    
    for (i = 1; i < WORD_SIZE; ++i)
    {
        word = (word << WORD_SIZE) | (unsigned char)c;
    }
    
    return word;
}
