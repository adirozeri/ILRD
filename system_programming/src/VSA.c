/******************************************************************************
File: VSA.c
Name: Adir Ozeri
Date: 15-11-2025
Reviewer: Nadav
******************************************************************************/
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */

#include "VSA.h"

#define SUCCESS 0
#define FAILURE 1

#define TRUE 1
#define FALSE 0

#define WORDSIZE (sizeof(size_t))
#define GETALIGNEDBLOCSIZE(bsize) (((bsize) + ((WORDSIZE) - ((bsize) % (WORDSIZE))) % (WORDSIZE)))
#define WORDSINBLOCK(bsize) (GETALIGNEDBLOCSIZE(bsize) / (WORDSIZE))
#define END_ALLOC 0xDEADBEEF
#define MAX(a,b) ((a) < (b) ? (b) : (a))
#define MYKEY (1)
#define IsEven(a) (0 == ((a) % 2))
#define AddIsNotEndBloc(x) ((*(size_t*)(x)) != (END_ALLOC))
#define MetadataSize (sizeof(VSA_t))
static void SetMetadata(void* metadata_loc, size_t next_location);
static VSA_t* FindNextUnallocated(VSA_t* add);
static VSA_t* FindNextAllocated(VSA_t* add);
static void Merge(VSA_t* start, VSA_t* end);
static void Allocate(VSA_t* free_block_start, int rest, size_t n_bytes);
static void ToggleAlloctionState(VSA_t* block);
struct VSA
{
    size_t vsa;
#ifndef NDEBUG 
    int key;
#endif
}; 


VSA_t* VSAInit(void* mem_block, size_t n_bytes)
{
	size_t end_adress = 0;
	assert(mem_block);
	assert(n_bytes > 0);
	n_bytes -= n_bytes % WORDSIZE;
	assert(0 == n_bytes % WORDSIZE);
	
	end_adress = (size_t)((char*)mem_block + n_bytes - WORDSIZE);
	*(size_t*)end_adress = (size_t)END_ALLOC;
	
	SetMetadata(mem_block,  end_adress);
	
	return (VSA_t*)mem_block ;
}

void* VSAAlloc(VSA_t* vsa, size_t n_bytes)
{
	VSA_t* current = vsa;
	VSA_t* free_block_start;
	int tail_size = 0;	
	assert(vsa);
	
	n_bytes = GETALIGNEDBLOCSIZE(n_bytes);
	while (AddIsNotEndBloc(current))
	{
		current = FindNextUnallocated(current); 
		
		if (!AddIsNotEndBloc(current))
		{
			break;
		}
		
		free_block_start = current;
		current = FindNextAllocated(current);
		
		Merge(free_block_start, current);
		
		tail_size = (size_t)current - (size_t)free_block_start - MetadataSize - n_bytes;
		
		if (0 <= tail_size)
		{
			Allocate(free_block_start, tail_size, n_bytes);

			return (char*)free_block_start + MetadataSize; 
		}
	}
	
	return NULL;
}

void VSAFree(void* to_free)
{
	VSA_t* metadata_loc = NULL;
	
	
	if (NULL == to_free)
	{
		return;
	}
	metadata_loc = (VSA_t*)((char*)to_free - MetadataSize);
	#ifndef NDEBUG
	assert(metadata_loc->key == MYKEY);
	#endif
	assert(!IsEven(metadata_loc->vsa));
	ToggleAlloctionState(metadata_loc);
	
}

size_t VSALargestBlock(VSA_t* vsa)
{
	VSA_t* add = vsa;
	VSA_t* free_block_start = NULL;
	size_t curr_size = 0; 
	size_t max_sum = 0;
	assert(vsa);
	#ifndef NDEBUG
	assert(vsa->key == MYKEY);
	#endif
	while (AddIsNotEndBloc(add))
	{
		
		add = FindNextUnallocated(add); 
		if (!AddIsNotEndBloc(add))
		{
			break;
		}
		
		free_block_start = add;
		add = FindNextAllocated(add);
		
		curr_size = (size_t)add - (size_t)free_block_start - MetadataSize;
		
		max_sum = MAX(max_sum, curr_size);
	}
	
	return max_sum;
}

/* setting metadata at adress metadata_loc with next_location */
static void SetMetadata(void* metadata_loc, size_t next_location)
{
	if (AddIsNotEndBloc(metadata_loc))
	{
		((VSA_t*)metadata_loc)->vsa = next_location;
		#ifndef NDEBUG
		((VSA_t*)metadata_loc)->key = MYKEY;
		#endif		
	}
}

/* iterates over allocated blocks untill reaching unallocated block */
static VSA_t* FindNextUnallocated(VSA_t* add)
{
    VSA_t* runner = add;
    
    while (AddIsNotEndBloc(runner) && !IsEven(runner->vsa))
    {
        runner = (VSA_t*)(runner->vsa ^ 1);
    }
    
    return runner;
}

/* iterates over unallocated blocks untill reaching allocated block */
static VSA_t* FindNextAllocated(VSA_t* add)
{
	VSA_t* runner = add;
	while (AddIsNotEndBloc(runner) && IsEven(runner->vsa))
	{
		runner = (VSA_t*)(runner->vsa);
	}
	return runner;
}

/* merging consecurive blocks from start (unallocated bloc) untill end (allocated block) */
static void Merge(VSA_t* start, VSA_t* end)
{
	if (AddIsNotEndBloc(start))
	{
		SetMetadata(start,  (size_t)end);
	}
}

/* spliiting a block and updating its tail */
static void Allocate(VSA_t* to_allocate, int rest, size_t n_bytes)
{		
	void* new_metatdata = NULL;
	if (rest <= (int)MetadataSize)         
	{
		ToggleAlloctionState(to_allocate);
	}
	else  
	{
		new_metatdata = (char*)to_allocate + n_bytes + MetadataSize;
		SetMetadata(new_metatdata, to_allocate->vsa);
		SetMetadata(to_allocate, ((size_t)new_metatdata)^1);
	}

}

/* making a block occupy */
static void ToggleAlloctionState(VSA_t* block)
{
	SetMetadata(block, block->vsa^1);
}

