#ifndef __STACK_H__
#define __STACK_H__

#include <stddef.h> /*size_t*/

typedef struct Stack stack_t;

/**
 * Function Name: StackCreate
 * 
 * Description:
 *   Initialize the stack with a given capacity and element size
 * 
 * Parameters:
 * 	 @param stack_capacity - Maximum capacity of stack (>0)
 *   @param element_size - Size (in bytes) of each element in stack (>0)
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Pointer to stack, or NULL if fails to allocate stack
 */
stack_t* StackCreate(size_t stack_capacity, size_t element_size);

/**
 * Function Name: StackPushElement
 * 
 * Description:
 *   Inserting an element into the top of the stack
 * 
 * Parameters:
 *   @param data - Element to insert to stack (must be valid)
 * 	 @param stack_t - Stack to operate on (must be valid). Stack cannot be full.
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   -
 */
void StackPushElement(const void* data, stack_t* stack);

/**
 * Function Name: StackPopElement
 * 
 * Description:
 *   Removing the top element from the stack
 * 
 * Parameters:
 *   @param stack - stack to operate on (must be valid). Stack cannot be empty.
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   -
 */
void StackPopElement(stack_t* stack);

/**
 * Function Name: StackPeek
 * 
 * Description:
 *   Displaying the top element in the stack
 * 
 * Parameters:
 *   @param stack - pointer to stack to operate on (must be valid). Stack cannot be empty - undefined. 
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Top element
 */
void* StackPeek(const stack_t* stack);

/**
 * Function Name: StackIsEmpty
 * 
 * Description:
 *   Checking whether the stack is empty
 * 
 * Parameters:
 *   @param stack - pointer to stack to operate on (must be valid).
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   1 if stack is empty, 0 otherwise.
 */
int StackIsEmpty(const stack_t* stack);

/**
 * Function Name: StackCount
 * 
 * Description:
 *   Counts the amount of elements in stack
 * 
 * Parameters:
 *   @param stack - pointer to stack to operate on (must be valid).
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Amount of elements in stack
 */
size_t StackCount(const stack_t* stack);

/**
 * Function Name: StackDestroy
 * 
 * Description:
 *   Deallocates the stack
 * 
 * Parameters:
 *   @param stack - pointer to address of stack to operate on (must be valid).
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   -
 */
void StackDestroy(stack_t* stack); 

/**
 * Function Name: StackGetCapacity
 * 
 * Description:
 *   Returns the stack capacity
 * 
 * Parameters:
 *   @param stack - stack to operate on (must be valid).
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Capacity of stack
 */
size_t StackGetCapacity(const stack_t* stack); 

#endif /*__STACK_H__*/