#ifndef __CIRCULARBUFFERTHREADSAFE_H__
#define __CIRCULARBUFFERTHREADSAFE_H__

#include <stddef.h> /*size_t*/

typedef struct CircularBuffer th_cbuffer_t;

/**
 * Name: CBufferCreate 
 * 
 * Description:
 *   Creates a Circular Buffer
 * 
 * Parameters:
 *   @param capacity - Capacity of buffer in bytes (>0).
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  pointer to buffer front on success, NULL on failure 
 */
th_cbuffer_t* TS_CBufferCreate(size_t capacity);

/**
 * Name: CBufferDestroy
 * 
 * Description:
 *   Frees the buffer
 * 
 *	Parameters:
 *   @param cbuffer - pointer to buffer. Must be valid.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Return:
 *  -
 */
void TS_CBufferDestroy(th_cbuffer_t* cbuffer);

/**
 * Name: CBufferWrite
 * 
 * Description:
 *   Writes nbytes of data from src to end of buffer 
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(nbytes)
 * 
 *  Parameters:
 *   @param cbuffer - pointer to buffer. Must be valid.
 *   @param data - the elements we want to write to the buffer. Must be valid.
 *                 e questionL
 *   @param nbytes - amount of bytes to write.
 * 
 * Return:
 *      Amount of bytes written. If less than nbytes, then buffer is full.
 *      If the buffer is full prior to write, returns 0
 */
size_t TS_CBufferWrite(th_cbuffer_t* cbuffer, const void* data, size_t nbytes); 

/**
 * Name: CBufferRead
 * 
 * Description:
 *   Reads nbytes of data from buffer to dest 
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(nbytes)
 * 
 *  Parameters:
 *   @param cbuffer - pointer to buffer. Must be valid.
 *   @param dest - where we're writing the buffer to. Must be valid.
 *   @param nbytes - amount of bytes to read.
 * 
 * Return:
 *      Amount of bytes read. If less than nbytes, then buffer is empty.
 *      If the buffer is empty prior to read returns 0
 */
size_t TS_CBufferRead(th_cbuffer_t* cbuffer, void* dest, size_t nbytes);  

/**
 * Name: CBufferIsEmpty
 * 
 * Description:
 *   checking whether the buffer is empty.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 *	Parameters:
 *   @param cbuffer - pointer to buffer. Must be valid.
 *
 * 
 *  Return:
 *		1 if buffer is empty , 0 otherwise
*/
int TS_CBufferIsEmpty( th_cbuffer_t* cbuffer);

/**
 * Function Name: CBufferSiz 
 * 
 * Description:
 *   Returns the capacity of the buffer
 * 
 * Parameters:
 *   @param cbuffer - pointer to buffer. Must be valid.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   Returns capacity in bytes
 * 
 */
size_t TS_CBufferSiz( th_cbuffer_t* cbuffer); 

/**
 * Function Name: CBufferFreeSpace 
 * 
 * Description:
 *   Checks free space left in buffer 
 * 
 * Parameters:
 *   @param cbuffer - pointer to buffer. Must be valid.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   Free space left in buffer in bytes
 */
size_t TS_CBufferFreeSpace( th_cbuffer_t* cbuffer);

#endif /* __CIRCULARBUFFERTHREADSAFE_H__ */   