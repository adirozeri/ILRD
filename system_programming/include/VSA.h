#ifndef __VSA_H__
#define __VSA_H__

#include <stddef.h>
/*
struct VSA
{
    size_t vsa;
#ifndef NDEBUG 
    int key;    // should be only in debug
#endif
}; 
*/
typedef struct VSA VSA_t;

/**
 * Name: VSAInit
 * 
 * Description:
 *   Initializes a block in memory the size of @param size -16 
 * 
 * Params:
 *      @param mem_block - a valid word-aligned address 
 *      @param n_bytes - size of the allocated @param mem_block (must by 2 word size bytes or more) TODO is there a minimus size?
 *  
 *  Space Complexity: O(1)
 *  Time Complexity: O(1) 
 *
 * Returns:
 *  VSA_t - VSA
 */
VSA_t* VSAInit(void* mem_block, size_t n_bytes);

/**
 * Name: VSAAlloc
 * 
 * Description:
 *   Allocates a block to the user.
 * 
 * Params:
 *      @param VSA_t - a valid VSA 
 *      @param nbytes - amount of bytes to allocate (aligned - rounded up).TODO is it aligned 
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 *
 * Returns:
 *  void* - address of allocated block, if failed, returns NULL.
 */
void* VSAAlloc(VSA_t*vsa, size_t n_bytes);

/**
 * Name : VSAFree
 * 
 * Description:
 *  Frees allocated blocks. //TODO can we pass memory that was allocated by a vsa?
 * 
 * Params:
 *    @param to_free - address of a valid allocated block to free.
 *                      freeing an already free block leads to undefined behavior 
 * 
 * Space Complexity : O(1)
 * Time Complexity : O(1)
 * 
 * Returns:
 *  - 
*/

void VSAFree(void* to_free);


/**
 * Name: VSALargestBlock
 * 
 * Description: 
 *    Returns size of largest free block in VSA
 *   
 * Params:
 *      @param VSA_t - a valid VSA
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 *
 * Returns:
 *    size_t - size of free block
 */
size_t VSALargestBlock(VSA_t* vsa);

#endif