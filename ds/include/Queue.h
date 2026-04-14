#ifndef __QUEUE_H__
#define __QUEUE_H__

#include <stddef.h> /*size_t*/


typedef struct Queue queue_t;

/*
struct Queue
{
    list_t* list;
};
*/


/**
 * Name: QueueCreate
 * 
 * Description:
 *   Creates a Queue
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  queue_t* - pointer to queue front if success, NULL if failed 
 */
queue_t* QueueCreate(void);

/**
 * Name: QueueDestroy
 * 
 * Description:
 *   Frees the queue
 * 
 *	Parameters:
 *   @param q - pointer to queue. Must be valid.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 *
 * Return:
 *  Void.
 */
void QueueDestroy(queue_t* q);

/**
 * Name: QueueEnqueue
 * 
 * Description:
 *   adds the new element to the end of Queue.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
	Parameters:
 *   @param q - pointer to queue. Must be valid.
 *   @param new_element - the element we want to add to the queue.
 * 
 * Return:
 *      int - 0 on success, 1 on fail
 */
int QueueEnqueue(queue_t* q, const void* new_element);

/**
 * Name: QueueDequeue
 * 
 * Description:
 *   Removes the first element in Queue.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
	Parameters:
 *   @param q - pointer to queue. Must be non-empty and valid.
 *
 * Return:
 *  Void.
 */
void QueueDequeue(queue_t* q);


/**
 * Name: QueuePeek
 * 
 * Description:
 *   Returns the data of the first element in a valid, non-empty queue.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
	Parameters:
 *   @param q - pointer to queue. Must be valid.
 *
 * 
 * Return:
 *	the top element in the queue.
 */
void* QueuePeek(const queue_t* q);

/**
 * Name: QueueIsEmpty
 * 
 * Description:
 *   checking whether the Queue is empty.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
	Parameters:
 *   @param q - pointer to queue 
 *
 * 
 * Return:
		int- 1 if queue is empty , 0 otherwise
*/
int QueueIsEmpty(const queue_t* q);

/**
 * Function Name: QueueCount
 * 
 * Description:
 *   Counts the number of elements in the queue
 * 
 * Parameters:
 *   @param queue - A valid queue.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   Size of queue
 * 
 */
size_t QueueCount(const queue_t* q);

#endif /*__QUEUE_H__*/