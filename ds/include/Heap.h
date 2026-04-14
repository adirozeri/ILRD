#ifndef __HEAP_H__
#define __HEAP_H__

#include <stddef.h> /* size_t */

typedef struct Heap heap_t;

typedef int(*heap_cmp_t)(const void* data1, const void* data2);
typedef int(*heap_is_match_t)(const void* data, void* param);

/**
 * Function Name: HeapCreate
 * 
 * Description:
 *   Creates a max heap
 * 
 * Parameters:
 *   @param cmp - A valid comparison function pointer.
 *   
 * Space Complexity: O(1) 
 * Time Complexity: O(1)
 *
 * Returns:
 *   Pointer to heap on successgule, NULL otherwise
 */
heap_t* HeapCreate(heap_cmp_t cmp);

/**
 * Function Name: HeapDestroy
 * 
 * Description:
 *   Frees the heap memory
 * 
 * Parameters:
 *   @param heap - pointer to a valid heap
 *   
 * Space Complexity: O(1)
 * Time Complexity: O(n)
 *
 */
void HeapDestroy(heap_t* heap);

/**
 * Function Name: HeapInsert
 * 
 * Description:
 *   Insert new element in the hash table
 * 
 * Parameters:
 *   @param heap - Pointer to a vlid heap
 *   @param data - Pointer to a vlid data (Non Null)
 *   
 * Space Complexity: O(log n) 
 * Time Complexity: O(log n)
 *
 * Returns:
 *   0 for successful insertion, 1 otherwise
 */
int HeapInsert(heap_t* heap, const void* data);

/**
 * Function Name: HeapPeek
 * 
 * Description:
 *   Returns pointer to the maximum element in the heap without removing it.
 * 
 * Parameters:
 *   @param heap - Pointer to a vlid heap
 *   
 * Space Complexity: O(1)
 * Time Complexity: O(1)
 *
 * Returns:
 *   Pointer to the maximum element in the heap.
 */
void* HeapPeek(const heap_t* heap);

/**
 * Function Name: HeapPop
 * 
 * Description:
 *   Removes and returns the maximum element from the heap.
 * 
 * Parameters:
 *   @param heap - Pointer to a vlid heap
 *   
 * Space Complexity: O(log n) 
 * Time Complexity: O(log n)
 *
 * Returns:
 *   Pointer to the removed maximum element.
 */
void* HeapPop(heap_t* heap);

/**
 * Function Name: HeapIsEmpty
 * 
 * Description:
 *   Checks if the heap is empty.
 * 
 * Parameters:
 *   @param heap - pointer to a vlid heap
 *   
 * Space Complexity: O(1)
 * Time Complexity: O(1)
 *
 * Returns:
 *   1 if heap table is empty, 0 otherwise
 */
int HeapIsEmpty(const heap_t* heap);

/**
 * Function Name: HeapSize
 * 
 * Description:
 *   Returns the number of elements in the heap.
 * 
 * Parameters:
 *   @param heap - pointer to a vlid heap
 *   
 * Space Complexity: O(1)
 * Time Complexity: O(1)
 *
 * Returns:
 *   Number of elements in the heap.
 */
size_t HeapSize(const heap_t* heap);

/**
 * Function Name: HeapRemove
 * 
 * Description:
 *   Searches for and removes an element matching the given criteria.
 * 
 * Parameters:
 *   @param heap - pointer to a vlid heap
 *   @param callback - valid match function pointer
 *   @param param - Parameter to pass to callback function.
 *   
 * Space Complexity: O(1)
 * Time Complexity: O(n)
 *
 * Returns:
 *   Pointer to removed element if found, NULL if not found.
 */
void* HeapRemove(heap_t* heap, heap_is_match_t callback, void* param);

#endif /* __HEAP_H__ */