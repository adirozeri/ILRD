
#ifndef __SORTEDLIST_H__
#define __SORTEDLIST_H__

#include <stddef.h> /*size_t*/
#include <sys/types.h> /*ssize_t*/

#include "DLL.h" /*dll_iterator_t*/

typedef struct SortedList sort_list_t;

typedef struct SortedListIterator
{
	dll_iterator_t iter;
	
#ifndef NDEBUG

	sort_list_t* list_id; /*should be only in debug*/
	
#endif

}sort_iterator_t;

/* Returns: negative value if data1 < data2, 
			positive value if data1 > data2,
			0 if data1 == data2*/
typedef int (*compare_func_t) (const void* data1, const void* data2);

/* Returns:  1 if True , 0 if False  */
typedef int (*is_match_func_t) (const void* data, void* param);

/*
struct SortedList
{
	compare_func_t cmp_func;
	dllist_t* list;
};
*/

/**
 * Name: SortedListCreate
 * 
 * Description:
 *   Creates a SortedList list
 * 
 * Parameters:
 *  @param cmp - Comparison function
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  sort_list_t* - pointer to list on success, NULL on fail 
 */
 
sort_list_t* SortedListCreate(compare_func_t cmp);

/**
 * Function Name: SortedListDestroy    
 * 
 * Description:
 *   Frees the list's memory.
 * 
 * Parameters: 
 *   @param list - pointer to a valid SortedList list
 * 
 *  Space Complexity: O(1) 
 *  Time Complexity: O(n) 
 * 
 */
void SortedListDestroy(sort_list_t* list);

/**
 * Function Name: SortedListIsEmpty
 * 
 * Description:
 *   Check if the SortedList is empty
 * 
 * Parameters:
 *   @param list - pointer to a valid SortedList list
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   True if list is empty, False otherwise
 * 
 */
int SortedListIsEmpty(const sort_list_t* list);

/**
 * Function Name: SortedListSize
 * 
 * Description:
 *   Returns the size of the SortedList
 * 
 * Parameters:
 *   @param list - pointer to a valid SortedList list
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   size of SortedList
 * 
 */
 
size_t SortedListSize(const sort_list_t* list);

/**
 * Function Name: SortedListBegin
 * 
 * Description:
 *   The function returns the first element in the SortedList
 * 
 * Parameters:
 *   @param list - pointer to a valid SortedList list
 * 
 * Space Complexity: O(1)
 * Time Complexity: O(1)
 * 
 * Returns:
 *   sort_iterator_t - returns the pointer to the first element in the SortedList, or SortedListEnd(list) if empty.
 */
sort_iterator_t SortedListBegin(sort_list_t* list);

/**
 * Function Name: SortedListEnd
 * 
 * Description:
 *   The function returns the next of the last valid SortedList element
 * 
 * Parameters:
 *   @param list - pointer to a valid SortedList list
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   sort_iterator_t - pointer to next of the last valid SortedList element
 * 
 */
sort_iterator_t SortedListEnd(sort_list_t* list);

/**
 * Function Name: SortedListInsert
 * 
 * Description:
 *   Insert new element in the SortedList.
 * 
 * Parameters:
 *   @param list - pointer to a valid SortedList list
 *   @param data - data to insert
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   sort_iterator_t - pointer to the inserted element on success, or SortedListEnd(list) on fail.
 */
sort_iterator_t SortedListInsert(sort_list_t* list, const void* data);

/**
 * Function Name: SortedListRemoveAt
 * 
 * Description:
 *   the function removes the element in the SortedList pointed by the iterator.
 * 
 * Parameters:
 *   @param to_remove - iterator of valid SortedList element
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   sort_iterator_t - returns the pointer for the next element in the SortedList.
 */
sort_iterator_t SortedListRemoveAt(sort_iterator_t to_remove);

/**
 * Function Name: SortedListPopFront
 * 
 * Description:
 *   Removes first valid element in SortedList
 * 
 * Parameters:
 *   @param list - pointer to a valid non-empty SortedList list
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   void* - data of the popped element
 */
void* SortedListPopFront(sort_list_t* list);

/**
 * Function Name: SortedListPopBack
 * 
 * Description:
 *   Removes last valid element in SortedList
 * 
 * Parameters:
 *   @param list - pointer to a valid non-empty SortedList list
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   void* - data of the popped element
 */
void* SortedListPopBack(sort_list_t* list);

/**
 * Function Name: SortedListGetData
 * 
 * Description:
 *   Get the data from the iterator
 * 
 * Parameters:
 *   @param current - iterator of valid SortedList element
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *   void* - returns the data of the current SortedList element.
 * 
 */ 
void* SortedListGetData(const sort_iterator_t current);

/**
 * Function Name: SortedListNext
 * 
 * Description:
 *   The function returns the next element of the SortedList
 * 
 * Parameters:
 *   @param current - iterator of valid SortedList element
 * 
 * Returns:
 *   sort_iterator_t - iterator for the next element in the SortedList
 * 
 */
sort_iterator_t SortedListNext(const sort_iterator_t current);

/**
 * Function Name: SortedListPrev
 * 
 * Description:
 *   The function returns the previous element of the SortedList
 * 
 * Parameters:
 *   @param current - iterator of valid SortedList element
 * 
 * Returns:
 *   sort_iterator_t - iterator for the previous element in the SortedList
 * 
 */
sort_iterator_t SortedListPrev(const sort_iterator_t current);

/**
 * Function Name: SortedListIsEqual
 * 
 * Description:
 *   Compares 2 iterators' addresses
 * 
 * Parameters:
 *   @param cmp1 - first SortedList's element for the comparision.
 *   @param cmp2 - second SortedList's element for the comparision.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   int - Returns true (1) if the iterators are equal, false (0) otherwise
 * 
 */
 
int SortedListIsEqual(const sort_iterator_t cmp1, const sort_iterator_t cmp2);  

/**
 * Function Name: SortedListFind
 * 
 * Description:
 *   The function find a SortedList's element, in range of from first indicated element (included) to second
 *   indicated element (not included). Returns the first element it finds according to the list's compare function.
 * 
 * Parameters:
 *   @param list - a pointer to a valid SortedList list
 *   @param from - Start of search range, including.
 *   @param to - End of search range, excluding.
 *   @param to_find - The data that we want to find in list
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   sort_iterator_t - Returns the iterator or 'to' param if doesn't find.
 * 
 */
sort_iterator_t SortedListFind(const sort_list_t* list, sort_iterator_t from, sort_iterator_t to, void* to_find);

/**
 * Function Name: SortedListFindIf
 * 
 * Description:
 *   The function find a SortedList's element by match function, in range of from first indicated element (included) to second
 *   indicated element (not included). Returns the first element it finds according to the is_matcher function.
 * 
 * Parameters:
 *   @param from - Start of search range, including.
 *   @param to - End of search range, excluding.
 *   @param is_matcher - given match function by the user.
 *   @param param - parameter
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   sort_iterator_t - Returns the iterator or 'to' param if doesn't find.
 * 
 */
sort_iterator_t SortedListFindIf(sort_iterator_t from, sort_iterator_t to, is_match_func_t is_matcher, void* param);

/**
 * Function Name: SortedListForEach
 * 
 * Description:
 *   The function operates on SortedList's elements by operation function, in range of from first indicated element (included)
 *   to second indicated element (excluded).
 * 
 * Parameters:
 *   @param from - SortedList's element from which the user wants to operate (including). 
 *   @param to - SortedList's element to which the user wants to operate (excluding).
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
int SortedListForEach(sort_iterator_t from, sort_iterator_t to, op_func_t op, void* param); 

/**
*   Function Name: SortedListsMerge
*    
* 
*   Description: 
*       merge two soerted lists to one sorted list.
*       
*   Parameters:
*     @param list1 - a pointer to a valid SortedList list
*     @param list2 - a pointer to a valid SortedList list
*  
*   Space Complexity: O(1)
*   Time Complexity: O(n) 
* 
*   Returns:
*       -
*/
void SortedListsMerge(sort_list_t* list1, sort_list_t* list2);

#endif /* __SORTEDLIST_H__ */