#ifndef __SLL_H__
#define __SLL_H__

#include <stddef.h> /*size_t*/

typedef struct LinkedList list_t;
typedef struct SLLNode* sll_iterator_t;

/* Returns: 0 if matched, non-zero value (otherwise)*/
typedef int (*match_func_t) (const void* data, void* param);

/* Returns:  0 - on success  */
typedef int (*op_func_t) (const void* data, void* param);

/**
 * Name: SLLCreate
 * 
 * Description:
 *   Creates a linked list
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  list_t* - pointer to list if success NULL if failed 
 */
 
list_t* SLLCreate(void);

/**
 * Function Name: SLLDestroy    
 * 
 * Description:
 *   Frees the list's memory.
 * 
 * Parameters: 
 *   @param list - the list we want to free, (must be valid). SLL cannot be empty - undefined. 
 * 
 *  Space Complexity: O(1) 
 *  Time Complexity: O(n) 
 * 
 * Returns:
 *   Void.
 * 
 */
void SLLDestroy(list_t* list);

/**
 * Function Name: SLLIsEmpty
 * 
 * Description:
 *   Check if the SLL is empty
 * 
 * Parameters:
 *   @param list - the list we want to free, (must be valid). SLL cannot be empty - undefined.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   True if list is empty, False otherwise
 * 
 */
int SLLIsEmpty(const list_t* list);

/**
 * Function Name: SLLSize
 * 
 * Description:
 *   Returns the size of the SLL
 * 
 * Parameters:
 *   @param list - the SLL 
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   size_t - size of SLL
 * 
 */
 
size_t SLLSize(const list_t* list);

/**
 * Function Name: SLLBegin
 * 
 * Description:
 *   The function returns the first element in the SLL
 * 
 * Parameters:
 *   @param list - pointer to SLL list
 * 
 * Space Complexity: O(1)
 * Time Complexity: O(1)
 * 
 * Returns:
 *   sll_iterator_t - returns the pointer to the first element in the SLL
 *
 * 
 * 
 */
 
sll_iterator_t SLLBegin(const list_t* list);

/**
 * Function Name: SLLEnd
 * 
 * Description:
 *   return the one-after-last SLL element (invalid node) 
 * 
 * Parameters:
 *   @param list - the SLL 
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   sll_iterator_t - pointer to the one-after-last SLL element 
 * 
 */
sll_iterator_t SLLEnd(const list_t* list);

/**
 * Function Name: SLLInsert
 * 
 * Description:
 *   Insert new element in the SLL before the iterator (must be valid). SLL cannot be empty - undefined. 
 * 
 * Parameters:
 *   @param list - the SLL 
 *   @param data - data to insert
 *   @param where - where to insert the data
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   sll_iterator_t - pointer to the inserted element 
 * 
 */
/*purpose: insert the data before the desired node delivered*/
sll_iterator_t SLLInsert(list_t* list, const void* data, sll_iterator_t where);

/**
 * Function Name: SLLRemoveAt
 * 
 * Description:
 *   the function removes the element in the SLL pointed by the iterator.
 * 
 * Parameters:
 *   @param list - SLL cannot be empty - undefined. 
 *   @param to_remove - Removes element pointed by the iterator.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   sll_iterator_t - returns the pointer for the next element in the SLL.
 * 
 */
sll_iterator_t SLLRemoveAt(list_t* list, sll_iterator_t to_remove);

/**
 * Function Name: GetData
 * 
 * Description:
 *   get the data from the iterator
 * 
 * Parameters:
 *   @param current - valid list element
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *   void* - returns the data saved on the current SLL's element.
 * 
 */ 
void* SLLGetData(const sll_iterator_t current);

/**
 * Function Name: Next
 * 
 * Description:
 *   the function gets the current iterator pointer and returns the address that it points to.
 * 
 * Parameters:
 *   @param current - Current pointer to a valid SLL's element 
 * 
 * Returns:
 *   sll_iterator_t - iterator for the next element in the SLL
 * 
 */
sll_iterator_t SLLNext(const sll_iterator_t current);

/**
 * Function Name: SetData
 * 
 * Description:
 *   set the data in the current element
 * 
 * Parameters:
 *   @param current - the current element
 *   @param data - the new data to set
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * 
 */
void SLLSetData(sll_iterator_t current, void* data);

/**
 * Function Name: IsEqual
 * 
 * Description:
 *   Compares 2 iterators addresses
 * 
 * Parameters:
 *   @param cmp1 - first SLL's element for the comparision.
 *   @param cmp2 - second SLL's element for the comparision.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   int - returns true (1) if the iterators are equal, false (0) otherwise
 * 
 */
 
int SLLIsEqual(const sll_iterator_t cmp1, const sll_iterator_t cmp2);  

/**
 * Function Name: Find
 * 
 * Description:
 *   The function find a SLL's element by match function, in range of from first indicated element (included) to second
 *   indicated element (not included). Returns the first element it finds.
 * 
 * Parameters:
 *   @param from - Start of search range, including.
 *   @param to - End of search range, excluding.
 *   @param matcher - the match function which the user provides for finding the desired element.
 *   @param param - The comparison param that used also in the match function
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   sll_iterator_t - Returns the iterator or NULL if fails.
 * 
 */
/*including from, excluding to */
sll_iterator_t SLLFind(const sll_iterator_t from, const sll_iterator_t to, match_func_t matcher, void* param);

/*including from, excluding to */
/**
 * Function Name: ForEach
 * 
 * Description:
 *   The function operates on SLL's elements by operation function, in range of from first indicated element to second
 *   indicated element.
 * 
 * Parameters:
 *   @param from - SLL's element from which the user wants to operate. 
 *   @param to - SLL's element to which the user wants to operate.
 *   @param op - the operation function which the user specified, 
 *   @param param - pointer to the param of the op function.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n) 
 * 
 * Returns:
 *   int - returns 0 upon success, non-zero value in case of failure
 * 
 */
int SLLForEach(sll_iterator_t from, const sll_iterator_t to, op_func_t op, void* param); 



/*user function*/


#endif /*__SLL_H__*/

/*
struct SLLNode{

 void* data;
 node_t* next;
};

struct LinkedList
{
    node_t* head;
    node_t* tail;
};

*/