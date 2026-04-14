#ifndef __FSA_H__
#define __FSA_H__

#include <stddef.h> /*size_t*/

typedef void* FSA_t;

/**
 * Name: FSAInit
 * 
 * Description:
 *   Initializes a Fixed Sized Allocator
 * 
 * Params:
 *      @param mem - a valid word-aligned address
 *      @param block_size - block size (in bytes) that will be allocated each time (>0)
 *      @param block_num - total amount of blocks (>0)
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 *
 * Returns:
 *  FSA_t - FSA
 */
FSA_t FSAInit(void* mem, size_t block_size, size_t block_num);

/**
 * Name: FSAAlloc
 * 
 * Description:
 *   Allocates a block to the user.
 * 
 * Params:
 *      @param FSA_t - a valid FSA
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  void* - address of allocated block, if failed, returns NULL
 */
void* FSAAlloc(FSA_t fsa); 

/**
 * Name : FSAFree
 * 
 * Description:
 *  Frees allocated blocks.
 * 
 * Params:
 *      @param FSA_t - a valid FSA
 *      @param to_free - address of a valid allocated block to free.
 *                      freeing an already free block leads to undefined behavior
 * 
 * Space Complexity : O(1)
 * Time Complexity : O(1)
 * 
 * Returns:
 *  -
*/
void FSAFree(FSA_t fsa, void* to_free);

/**
 * Name: FSASuggestSize
 * 
 * Description: 
 *     Calculates suggested size for FSAInit given block size and amount.
 *   
 * Params:
 *      @param block_size - block size (in bytes) that will be allocated each time (>0)
 *      @param block_num - total amount of blocks (>0)
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *    size_t - Suggested size (in bytes) for FSAInit
 */
size_t FSASuggestSize(size_t block_size, size_t block_num);

/**
 * Name: FSACountFreeBlocks
 * 
 * Description: 
 *    Returns amount of free blocks in FSA
 *   
 * Params:
 *      @param FSA_t - a valid FSA
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 *
 * Returns:
 *    size_t - Amount of free blocks
 */
size_t FSACountFreeBlocks(FSA_t fsa);

#endif /*__FSA_H__*/
