#ifndef __PRIORITYQUEUE_H__
#define __PRIORITYQUEUE_H__

#include <stddef.h> /*size_t*/

typedef struct PriorityQueue pqueue_t;

/* Returns: negative value if data1 < data2, 
			positive value if data1 > data2,
			0 if data1 == data2
			
			If data1 < data2, then data2 has higher priority than data1
*/
typedef int (*pqueue_compare_func_t) (const void* data1, const void* data2);

/* Returns:  1 if True , 0 if False  */
typedef int (*pqueue_is_match_func_t) (const void* data, void* param);

/**
 * Name: PriorityQueueCreate
 * 
 * Description:
 *   Creates a PriorityQueue
 * 
 * Parameters:
 *  @param compare_func - a valid comparison function between inserted elements TODO what are invalid values?
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  pqueue_t* - pointer to PriorityQueue on success, NULL on fail 
 */
pqueue_t* PriorityQueueCreate(pqueue_compare_func_t compare_func);

/**
 * Function Name: PriorityQueueDestroy    
 * 
 * Description:
 *   Destroys the PriorityQueue.
 * 
 * Parameters: 
 *   @param list - pointer to a valid PriorityQueue
 * 
 *  Space Complexity: O(1) 
 *  Time Complexity: O(n) 
 * 
 */
void PriorityQueueDestroy(pqueue_t* pqueue);


/**
 * Function Name: PriorityQueueEnqueue
 * 
 * Description:
 *   Insert new element in the PriorityQueue.
 * 
 * Parameters:
 *   @param list - pointer to a valid PriorityQueue
 *   @param data - data to insert
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   0 on success, 1 on fail.
 */
int PriorityQueueEnqueue(pqueue_t* pqueue, const void* data);


/**
 * Function Name: PriorityQueueDequeue
 * 
 * Description:
 *   the function removes the first element in the PriorityQueue.
 * 
 * Parameters:
 *   @param pqueue - a valid PriorityQueue pointer
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   void* - the removed element.
 */
void* PriorityQueueDequeue(pqueue_t* pqueue);

/**
 * Name: PriorityQueuePeek
 * 
 * Description:
 *   Returns the data of the first element in a valid, non-empty PriorityQueue.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
	Parameters:
 *   @param pqueue - pointer to PriorityQueue. Must be valid.
 *
 * 
 * Return:
 *	the top element in the PriorityQueue.
 */
void* PriorityQueuePeek(const pqueue_t* pqueue);

/**
 * Name: PriorityQueueIsEmpty
 * 
 * Description:
 *   checking whether the PriorityQueue is empty.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
	Parameters:
 *   @param pqueue - pointer to PriorityQueue 
 *
 * 
 * Return:
		int- 1 if queue is empty , 0 otherwise
*/
int PriorityQueueIsEmpty(const pqueue_t* pqueue);

/**
 * Function Name: PriorityQueueSize
 * 
 * Description:
 *   Returns the size of the PriorityQueue
 * 
 * Parameters:
 *   @param list - pointer to a valid PriorityQueue
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   size of PriorityQueue 
 * 
 */
size_t PriorityQueueSize(const pqueue_t* pqueue);

/**
 * Function Name: PriorityQueueDestroy    
 * 
 * Description:
 *   Empties the PriorityQueue. Keeps it valid.
 * 
 * Parameters: 
 *   @param list - pointer to a valid PriorityQueue
 * 
 *  Space Complexity: O(1) 
 *  Time Complexity: O(n) 
 * 
 */
void PriorityQueueClear(pqueue_t* pqueue);

/**
 * Function Name: PriorityQueueErase
 * 
 * Description:
 *   The function finds element according to match function and removes it from the PriorityQueue.
 * 
 * Parameters:
 *   @param pqueue - a valid PriorityQueue pointer
 *   @param is_matcher - a valid match function given by the user to compare with queue elements. TODO invalid values? param?
 *   @param param - parameter to pass on to match function
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   void* - returns the element, or NULL if no match was found.
 */
void* PriorityQueueErase(pqueue_t* pqueue, pqueue_is_match_func_t match_func, void* param);

#endif /*__PRIORITYQUEUE_H__*/