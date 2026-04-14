/******************************************************************************
File: CircularBuffer.c
Name: Adir Ozeri
Date: 23-10-2025
Reviewer: 
******************************************************************************/

#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */
#include <string.h> /* memmove */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>


#define CHECK_PTHREAD(func_call) \
    do { \
        int ret = (func_call); \
        if (0 != ret) \
        { \
            fprintf(stderr, "Error in %s: %s\n", #func_call, strerror(ret)); \
            exit(EXIT_FAILURE); \
        } \
    } while (0)


#include "CircularBufferThreadSafe.h"

#define MIN(a,b) (a)<(b) ? (a) : (b);
#define SIZE_MAX ((size_t)-1)

struct CircularBuffer
{
	size_t capacity;
	size_t read_loc;
	size_t count;
	sem_t sem_read;
	sem_t sem_write;
	pthread_mutex_t mutext_produders;
	pthread_mutex_t mutext_consumers;
	char buffer[1];
};

th_cbuffer_t* TS_CBufferCreate(size_t capacity)
{
	th_cbuffer_t* cbuffer = malloc(offsetof(th_cbuffer_t, buffer) + capacity);
	
	if (NULL == cbuffer)
	{
		return NULL;
	}
	
	if (capacity > SIZE_MAX - offsetof(th_cbuffer_t, buffer))
    {
		free(cbuffer);
        return NULL;
    }
	
	CHECK_PTHREAD(pthread_mutex_init(&(cbuffer->mutext_produders), NULL));
    CHECK_PTHREAD(pthread_mutex_init(&(cbuffer->mutext_consumers), NULL));
	CHECK_PTHREAD(sem_init(&(cbuffer->sem_write), 0, capacity));
    CHECK_PTHREAD(sem_init(&(cbuffer->sem_read), 0, 0));

	cbuffer->capacity = capacity;
	cbuffer->read_loc = 0;
	cbuffer->count = 0;
	
	return cbuffer;
}

void TS_CBufferDestroy(th_cbuffer_t* cbuffer)
{
	assert(cbuffer);
	CHECK_PTHREAD(pthread_mutex_destroy(&(cbuffer->mutext_produders)));
    CHECK_PTHREAD(pthread_mutex_destroy(&(cbuffer->mutext_consumers)));
	CHECK_PTHREAD(sem_destroy(&(cbuffer->sem_write)));
    CHECK_PTHREAD(sem_destroy(&(cbuffer->sem_read)));

	free(cbuffer);
}

size_t TS_CBufferWrite(th_cbuffer_t* cbuffer, const void* src, size_t nbytes)
{
	size_t first_segment_size = 0;
	size_t second_segment_size = 0;
	char* write_ptr = NULL;
	
	assert(cbuffer);
	assert(src);

	sem_wait(&(cbuffer->sem_write));
	pthread_mutex_lock(&(cbuffer->mutext_produders));

	write_ptr = cbuffer->buffer + (cbuffer->read_loc + cbuffer->count) % cbuffer->capacity;	
	
	nbytes = MIN(cbuffer->capacity - cbuffer->count, nbytes);
	first_segment_size = MIN(cbuffer->capacity - ((cbuffer->read_loc + cbuffer->count) % cbuffer->capacity), nbytes);
	second_segment_size = nbytes - first_segment_size;
	
	memmove(write_ptr, src, first_segment_size);
	memmove(cbuffer->buffer, (char*)src + first_segment_size, second_segment_size);
	cbuffer->count += nbytes;

	pthread_mutex_unlock(&(cbuffer->mutext_produders));
	sem_post(&(cbuffer->sem_read));
	
	return nbytes;
}

size_t TS_CBufferRead(th_cbuffer_t* cbuffer, void* dest, size_t nbytes)
{
	size_t first_segment_size = 0;
	size_t second_segment_size = 0;
	char* read_loc_ptr = NULL;
	
	assert(cbuffer);
	assert(dest);

	sem_wait(&(cbuffer->sem_read));
	pthread_mutex_lock(&(cbuffer->mutext_consumers));

	read_loc_ptr = cbuffer->buffer + cbuffer->read_loc;
	
	nbytes = MIN(cbuffer->count, nbytes);

	first_segment_size = MIN(cbuffer->capacity - cbuffer->read_loc, nbytes);
	second_segment_size = nbytes - first_segment_size;
	
	memmove(dest, read_loc_ptr, first_segment_size);
	memmove((char*)dest + first_segment_size, cbuffer->buffer, second_segment_size);
	
	cbuffer->read_loc = (cbuffer->read_loc + nbytes) % cbuffer->capacity;
	cbuffer->count -= nbytes;

	pthread_mutex_unlock(&(cbuffer->mutext_consumers));
	sem_post(&(cbuffer->sem_write));
	
	return nbytes;
}

int TS_CBufferIsEmpty(th_cbuffer_t* cbuffer)
{
	int ret;
	assert(cbuffer);
	pthread_mutex_lock(&(cbuffer->mutext_consumers));
	pthread_mutex_lock(&(cbuffer->mutext_produders));
	ret = (0 == cbuffer->count);
	pthread_mutex_unlock(&(cbuffer->mutext_produders));
	pthread_mutex_unlock(&(cbuffer->mutext_consumers));

	return ret;
}

size_t TS_CBufferSiz(th_cbuffer_t* cbuffer)
{
	size_t ret;

	assert(cbuffer);

	pthread_mutex_lock(&(cbuffer->mutext_consumers));
	pthread_mutex_lock(&(cbuffer->mutext_produders));
	ret = cbuffer->capacity;
	pthread_mutex_unlock(&(cbuffer->mutext_produders));
	pthread_mutex_unlock(&(cbuffer->mutext_consumers));

	return ret;
}

size_t TS_CBufferFreeSpace(th_cbuffer_t* cbuffer)
{
	size_t ret;

	assert(cbuffer);

	pthread_mutex_lock(&(cbuffer->mutext_consumers));
	pthread_mutex_lock(&(cbuffer->mutext_produders));
	ret = (cbuffer->capacity - cbuffer->count);
	pthread_mutex_unlock(&(cbuffer->mutext_produders));
	pthread_mutex_unlock(&(cbuffer->mutext_consumers));

	return ret;
}