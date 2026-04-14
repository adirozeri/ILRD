/******************************************************************************
File: FSA.c
Name: Adir Ozeri
Date: 11-11-2025
Reviewer: Omer
******************************************************************************/
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */

#include "FSA.h"

#define SUCCESS 0
#define FAILURE 1

#define TRUE 1
#define FALSE 0

#define WORDSIZE (sizeof(size_t))
#define GETALIGNEDBLOCSIZE(bsize) ((bsize) + ((WORDSIZE) - ((bsize) % (WORDSIZE))) % (WORDSIZE))
#define WORDSINBLOCK(bsize) (GETALIGNEDBLOCSIZE(bsize) / (WORDSIZE))
#define END_ALLOC 0xDEADBEAF

FSA_t FSAInit(void* mem, size_t block_size, size_t block_num)
{
    FSA_t fsa = NULL;
    char* current_block = NULL;
    char* next_block = NULL;
    size_t i = 0;
    
    assert(NULL != mem);
    assert(0 < block_size);
    assert(0 < block_num);
    
    fsa = (FSA_t)mem;
    current_block = (char*)mem + sizeof(size_t);

    *(size_t*)fsa = (size_t)current_block;

    for (i = 1; i < block_num; ++i)
    {
        next_block = current_block + WORDSINBLOCK(block_size) * sizeof(size_t);
        *(size_t*)current_block = (size_t)next_block;
        current_block = next_block;
    }

    *(size_t*)current_block = END_ALLOC;
    
    return fsa;
}

void* FSAAlloc(FSA_t fsa)
{
    void* allocated_block = NULL;
    size_t next_free_address = 0;
    
    assert(NULL != fsa);
    
    if (END_ALLOC == *(size_t*)fsa)
    {
        return NULL;
    }
    
    allocated_block = (void*)*(size_t*)fsa;
    
    next_free_address = *(size_t*)allocated_block;
    *(size_t*)fsa = next_free_address;
    
    return allocated_block;
}

void FSAFree(FSA_t fsa, void* to_free)
{
	assert(fsa);
	
	if (NULL == to_free)
	{
		return;
	}

	*(size_t*)to_free = *(size_t*)fsa;
	*(size_t*)fsa = (size_t)to_free;
}






size_t FSASuggestSize(size_t block_size, size_t block_num)
{
	assert(0 < block_size);
	assert(0 < block_num);
	
	return WORDSIZE + GETALIGNEDBLOCSIZE(block_size) * block_num;
}

size_t FSACountFreeBlocks(FSA_t fsa)
{
	FSA_t runner = fsa;
	size_t count = 0;
	assert(fsa);
	
	while (*(size_t*)runner != END_ALLOC)
	{
		++count;
		
		runner = (size_t*)(*(size_t*)runner);
	}
	
	return count;
}