#ifndef __VECTOR_H__
#define __VECTOR_H__

#include <stddef.h> /*size_t*/

/*--------------------------------------------------------------------
 * Public Function Declarations
 *--------------------------------------------------------------------*/

typedef struct Vector vector_t;

/**
 * Function Name: VectorCreate
 * 
 * Description:
 *   Initialize the vector with a given element size and initial capacity.
 * 
 * Parameters:
 *   @param element_size - Size (in bytes) of each element in vector (>0)
 *   @param initial_capacity - The initial capacity of the vector (>0)
 *   
 * Space Complexity: O(n) 
 * Time Complexity: O(1)
 *
 * Returns:
 *   Pointer to vector, or NULL if fails to allocate vector.
 */
vector_t* VectorCreate(size_t element_size, size_t initial_capacity);

/**
 * Function Name: VectorPushBack
 * 
 * Description:
 *   Inserts the element at the end of the vector
 * 
 * Parameters:
 *   @param vector - Vector to operate on (must be valid)
 *   @param element - Element to insert to vector (must be valid)
 *   
 * Space Complexity: O(1) amortized 
 * Time Complexity: O(1)
 *
 * Returns:
 *   0 on success, non-zero on failure
 */
int VectorPushBack(vector_t* vector, const void* element);

/**
 * Function Name: VectorGetAccess
 * 
 * Description:
 *   Returns access to given element at index in vector
 * 
 * Parameters:
 *   @param vector - pointer to vector to operate on (must be valid). vector cannot be empty - undefined. 
 *   @param index - index number to a given element in the vector. (0 <= index < vector_size). 
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Returns pointer to the element in given index in the vector;
 */
void* VectorGetAccess(vector_t* vector, size_t index);

/**
 * Function Name: VectorSafePopBack
 * 
 * Description:
 *   Removing the last element from the Vector
 * 
 * Parameters:
 *   @param Vector - Vector to operate on (must be valid). Vector cannot be empty.
 *   
 * Space Complexity: O(1).
 * Time Complexity: O(1).
 *
 * Returns: 
 *   0 on success, non-zero on failure
 */
int VectorSafePopBack(vector_t* vector);

/**
 * Function Name: VectorPopBack
 * 
 * Description:
 *   Removing the last element from the Vector and if needed, shrinks the Vector
 * 
 * Parameters:
 *   @param Vector - Vector to operate on (must be valid). Vector cannot be empty.
 *   
 * Space Complexity: O(1) amortized.
 * Time Complexity: O(1).
 *
 * Returns: 
 *   No return, void function
 */
int VectorPopBack(vector_t* vector);

/**
 * Function Name: VectorSize
 * 
 * Description:
 *   Counts the number of elements in the vector
 * 
 * Parameters:
 *   @param vector - pointer to vector to operate on (must be valid).
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Amount of elements in vector
 */
size_t VectorSize(const vector_t* vector);

/**
 * Function Name: VectorCapacity
 * 
 * Description:
 *   Returns the capacity of the vector
 * 
 * Parameters:
 *   @param vector - pointer to vector to operate on (must be valid).
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Returns the capacity of the vector
 */
size_t VectorCapacity(const vector_t* vector);

/**
 * Function Name: VectorReserve
 * 
 * Description:
 *   Updates the capacity of the vector to new capacity
 * 
 * Parameters:
 *   @param vector - pointer to address of vector to operate on (must be valid).
 *   @param new_capacity - new capacity to set the vector to.
 *   
 * Space/Time Complexity: O(n) worst case
 *
 * Returns:
 *   0 on success, non-zero on failure
 */
int VectorReserve(vector_t* vector, size_t new_capacity);

/**
 * Function Name: VectorShrink
 * 
 * Description:
 *   Shrinks the capacity of the vector to a size determined by the implementation
 * 
 * Parameters:
 *   @param vector - pointer to address of vector to operate on (must be valid).
 *   
 * Space/Time Complexity: O(n) worst case
 *
 * Returns:
 *   0 on success, non-zero on failure
 */
int VectorShrink(vector_t* vector);

/**
 * Function Name: VectorDestroy
 * 
 * Description:
 *   Deallocates the vector
 * 
 * Parameters:
 *   @param vector - pointer to address of vector to operate on (must be valid).
 *   
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   -
 */
void VectorDestroy(vector_t* vector);

#endif /* __VECTOR_H__ */