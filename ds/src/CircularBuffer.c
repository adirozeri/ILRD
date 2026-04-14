/******************************************************************************
File: CircularBuffer.c
Name: Adir Ozeri
Date: 23-10-2025
Reviewer: Juda
******************************************************************************/

#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */
#include <string.h> /* memmove */

#include "CircularBuffer.h"

#define MIN(a,b) (a)<(b) ? (a) : (b);
#define SIZE_MAX ((size_t)-1)

struct CircularBuffer
{
	size_t capacity;
	size_t read_loc;
	size_t count;
	char buffer[1];
};

cbuffer_t* CBufferCreate(size_t capacity)
{
	cbuffer_t* cbuffer = malloc(offsetof(cbuffer_t, buffer) + capacity);
	
	if (NULL == cbuffer)
	{
		return NULL;
	}
	
	if (capacity > SIZE_MAX - offsetof(cbuffer_t, buffer))
    {
		free(cbuffer);
        return NULL;
    }
	
	cbuffer->capacity = capacity;
	cbuffer->read_loc = 0;
	cbuffer->count = 0;
	
	return cbuffer;
}

void CBufferDestroy(cbuffer_t* cbuffer)
{
	assert(cbuffer);
	
	free(cbuffer);
}

size_t CBufferWrite(cbuffer_t* cbuffer, const void* src, size_t nbytes)
{
	size_t first_segment_size = 0;
	size_t second_segment_size = 0;
	char* write_ptr = NULL;
	
	assert(cbuffer);
	assert(src);
	
	write_ptr = cbuffer->buffer + (cbuffer->read_loc + cbuffer->count) % cbuffer->capacity;	
	
	nbytes = MIN(cbuffer->capacity - cbuffer->count, nbytes);
	first_segment_size = MIN(cbuffer->capacity - ((cbuffer->read_loc + cbuffer->count) % cbuffer->capacity), nbytes);
	second_segment_size = nbytes - first_segment_size;
	
	memmove(write_ptr, src, first_segment_size);
	memmove(cbuffer->buffer, (char*)src + first_segment_size, second_segment_size);

	cbuffer->count += nbytes;
	
	return nbytes;
}

size_t CBufferRead(cbuffer_t* cbuffer, void* dest, size_t nbytes)
{
	size_t first_segment_size = 0;
	size_t second_segment_size = 0;
	char* read_loc_ptr = NULL;
	
	assert(cbuffer);
	assert(dest);
	
	read_loc_ptr = cbuffer->buffer + cbuffer->read_loc;
	
	nbytes = MIN(cbuffer->count, nbytes);

	first_segment_size = MIN(cbuffer->capacity - cbuffer->read_loc, nbytes);
	second_segment_size = nbytes - first_segment_size;
	
	memmove(dest, read_loc_ptr, first_segment_size);
	memmove((char*)dest + first_segment_size, cbuffer->buffer, second_segment_size);
	
	cbuffer->read_loc = (cbuffer->read_loc + nbytes) % cbuffer->capacity;
	cbuffer->count -= nbytes;
	
	return nbytes;
}

int CBufferIsEmpty(const cbuffer_t* cbuffer)
{
	assert(cbuffer);

	return (0 == cbuffer->count);
}

size_t CBufferSiz(const cbuffer_t* cbuffer)
{
	assert(cbuffer);

	return cbuffer->capacity;
}

size_t CBufferFreeSpace(const cbuffer_t* cbuffer)
{
	assert(cbuffer);

	return (cbuffer->capacity - cbuffer->count);
}