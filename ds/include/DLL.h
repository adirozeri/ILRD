#ifndef __DLL_H__
#define __DLL_H__

#include <stddef.h> /*size_t*/
#include <sys/types.h> /*ssize_t*/

typedef struct DoublyLinkedList dllist_t;
typedef struct DLLNode* dll_iterator_t;

/*
struct DoublyLinkedList
{
    struct DLLNode head;
    struct DLLNode tail;
};

struct DLLNode
{
    void* data;
    struct DLLNode* next;
    struct DLLNode* prev;
};

*/

/* Returns: 0 if matched, non-zero value (otherwise)*/
typedef int (*match_func_t) (const void* data, const void* param);

/* Returns:  0 - on success  */
typedef int (*op_func_t) (const void* data, void* param);

/**
 * Name: DLLCreate
 * 
 * Description:
 *   Creates a doubly linked list
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  dllist_t* - pointer to list on success, NULL on fail 
 */
 
dllist_t* DLLCreate(void);

/**
 * Function Name: DLLDestroy    
 * 
 * Description:
 *   Frees the list's memory.
 * 
 * Parameters: 
 *   @param list - pointer to a valid DLL list
 * 
 *  Space Complexity: O(1) 
 *  Time Complexity: O(n) 
 * 
 */
void DLLDestroy(dllist_t* list);

/**
 * Function Name: DLLIsEmpty
 * 
 * Description:
 *   Check if the DLL is empty
 * 
 * Parameters:
 *   @param list - pointer to a valid DLL list
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   True if list is empty, False otherwise
 * 
 */
int DLLIsEmpty(const dllist_t* list);

/**
 * Function Name: DLLSize
 * 
 * Description:
 *   Returns the size of the DLL
 * 
 * Parameters:
 *   @param list - pointer to a valid DLL list
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   size of DLL
 * 
 */
 
size_t DLLSize(const dllist_t* list);

/**
 * Function Name: DLLBegin
 * 
 * Description:
 *   The function returns the first element in the DLL
 * 
 * Parameters:
 *   @param list - pointer to a valid DLL list
 * 
 * Space Complexity: O(1)
 * Time Complexity: O(1)
 * 
 * Returns:
 *   dll_iterator_t - returns the pointer to the first element in the DLL, or DLLEnd() if empty.
 */
dll_iterator_t DLLBegin(const dllist_t* list);

/**
 * Function Name: DLLEnd
 * 
 * Description:
 *   The function returns the next of the last valid DLL element
 * 
 * Parameters:
 *   @param list - pointer to a valid DLL list
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   dll_iterator_t - pointer to next of the last valid DLL element
 * 
 */
dll_iterator_t DLLEnd(const dllist_t* list);

/**
 * Function Name: DLLInsert
 * 
 * Description:
 *   Insert new element in the DLL before the iterator.
 * 
 * Parameters:
 *   @param list - pointer to a valid DLL list
 *   @param data - data to insert
 *   @param where - iterator of valid DLL element or DLLEnd().
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   dll_iterator_t - pointer to the inserted element on success, 
 			pointer to the next of the last valid DLL element on fail.
 */
dll_iterator_t DLLInsert(dllist_t* list, const void* data, dll_iterator_t where);

/**
 * Function Name: DLLRemoveAt
 * 
 * Description:
 *   the function removes the element in the DLL pointed by the iterator.
 * 
 * Parameters:
 *   @param to_remove - iterator of valid DLL element
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   dll_iterator_t - returns the pointer for the next element in the DLL.
 */
dll_iterator_t DLLRemoveAt(dll_iterator_t to_remove);

/**
 * Function Name: DLLGetData
 * 
 * Description:
 *   Get the data from the iterator
 * 
 * Parameters:
 *   @param current - iterator of valid DLL element
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *   void* - returns the data of the current DLL element.
 * 
 */ 
void* DLLGetData(const dll_iterator_t current);

/**
 * Function Name: DLLNext
 * 
 * Description:
 *   The function returns the next element of the DLL
 * 
 * Parameters:
 *   @param current - iterator of valid DLL element
 * 
 * Returns:
 *   dll_iterator_t - iterator for the next element in the DLL
 * 
 */
dll_iterator_t DLLNext(const dll_iterator_t current);

/**
 * Function Name: DLLPrev
 * 
 * Description:
 *   The function returns the previous element of the DLL
 * 
 * Parameters:
 *   @param current - iterator of valid DLL element
 * 
 * Returns:
 *   dll_iterator_t - iterator for the previous element in the DLL
 * 
 */
dll_iterator_t DLLPrev(const dll_iterator_t current);

/**
 * Function Name: DLLIsEqual
 * 
 * Description:
 *   Compares 2 iterators' addresses
 * 
 * Parameters:
 *   @param cmp1 - first DLL's element for the comparision.
 *   @param cmp2 - second DLL's element for the comparision.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   int - Returns true (1) if the iterators are equal, false (0) otherwise
 * 
 */
 
int DLLIsEqual(const dll_iterator_t cmp1, const dll_iterator_t cmp2);  

/**
 * Function Name: DLLFind
 * 
 * Description:
 *   The function find a DLL's element by match function, in range of from first indicated element (included) to second
 *   indicated element (not included). Returns the first element it finds.
 * 
 * Parameters:
 *   @param from - Start of search range, including.
 *   @param to - End of search range, excluding.
 *   @param matcher - the match function which the user provides for finding the desired element.
 *   @param param - The comparison param that is used in the match function
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   dll_iterator_t - Returns the iterator or 'to' param if fails.
 * 
 */
dll_iterator_t DLLFind(const dll_iterator_t from, const dll_iterator_t to, match_func_t matcher, void* param);

/**
 * Function Name: DLLMultiFind
 * 
 * Description:
 *   The function find DLLs element by match function, in range of from first indicated element (included) to second
 *   indicated element (not included). Copies matched elements to target list.
 * 
 * Parameters:
 *   @param from - Start of search range, including.
 *   @param to - End of search range, excluding.
 *   @param matcher - the match function which the user provides for finding the desired element.
 *   @param param - The comparison param that is used in the match function
 * 
 *   @outparam target - pointer to valid, empty list to fill with copies of matched elements.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   ssize_t - Returns number of matched elements, or -1 on fail
 * 
 */
ssize_t DLLMultiFind(const dll_iterator_t from, const dll_iterator_t to, match_func_t matcher, void* param, dllist_t* target);

/**
 * Function Name: DLLSplice
 * 
 * Description:
 *   Moves the range of elements in the list from first indicated element (included) to second
 *   indicated element (not included) to before the indicated element.
 * 
 * Parameters:
 *   @param from - pointer to element of the start of splice range, including.
 *   @param to - pointer to element of the end of splice range, excluding.
 *   @param where - pointer to element in list, splice will be inserted before it.
 * 
 *   from, to and where need to exist in the same list.
 *   where must be outside of the range [from, to)
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   dll_iterator_t - Returns the iterator of the previous to 'where'.
 * 
 */
dll_iterator_t DLLSplice(dll_iterator_t from, dll_iterator_t to, dll_iterator_t where);

/**
 * Function Name: DLLPushFront
 * 
 * Description:
 *   Insert new element in the beginning of DLL
 * 
 * Parameters:
 *   @param list - pointer to a valid DLL list
 *   @param data - data to insert
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   dll_iterator_t - pointer to the inserted element on success, 
 			pointer to the next of the last valid DLL element on fail.
 */
dll_iterator_t DLLPushFront(dllist_t* list, const void* data);

/**
 * Function Name: DLLPushBack
 * 
 * Description:
 *   Insert new element in the end of DLL
 * 
 * Parameters:
 *   @param list - pointer to a valid DLL list
 *   @param data - data to insert
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   dll_iterator_t - pointer to the inserted element on success, 
 			pointer to the next of the last valid DLL element on fail.
 */
dll_iterator_t DLLPushBack(dllist_t* list, const void* data);

/**
 * Function Name: DLLPopFront
 * 
 * Description:
 *   Removes first valid element in DLL
 * 
 * Parameters:
 *   @param list - pointer to a valid DLL list
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   dll_iterator_t - pointer to the new valid beginning element in DLL
 */
dll_iterator_t DLLPopFront(dllist_t* list);

/**
 * Function Name: DLLPopBack
 * 
 * Description:
 *   Removes last valid element in DLL
 * 
 * Parameters:
 *   @param list - pointer to a valid DLL list
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   dll_iterator_t - pointer to the next of the last valid DLL element in the list
 */
dll_iterator_t DLLPopBack(dllist_t* list);

/**
 * Function Name: DLLForEach
 * 
 * Description:
 *   The function operates on DLL's elements by operation function, in range of from first indicated element to second
 *   indicated element.
 * 
 * Parameters:
 *   @param from - DLL's element from which the user wants to operate. 
 *   @param to - DLL's element to which the user wants to operate.
 *   @param op - the operation function which the user specified, 
 *   @param param - pointer to the param of the op function.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n) 
 * 
 * Returns:
 *   int - returns 0 on success, 1 on failure
 * 
 */
int DLLForEach(dll_iterator_t from, const dll_iterator_t to, op_func_t op, void* param); 

#endif /* __DLL_H__ */