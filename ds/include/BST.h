#ifndef __BST_H__
#define __BST_H__

#include <stddef.h> /*size_t*/

typedef int (*bst_cmp_t)(const void* data1, void* data2);

/* An operation function. Must keep tree's order. Returns:  0 - on success */
typedef int (*bst_callback_t) (const void* data, void* param);

typedef struct BST BST_t;
typedef struct BSTNode bst_node_t;
typedef struct BSTIter bst_iterator_t;

struct BSTIter{
	bst_node_t* node;	
};


/*

struct BST{
	bst_node_t* root;
	bst_cmp_t cmp;
};

typedef struct BSTNode{
	void* data;
	bst_node_t* parent;
	bst_node_t* left;
	bst_node_t* right;	
};

*/


/**
 * Name: BSTCreate
 * 
 * Description:
 *   Creates a Binary Search Tree
 *
 * Parameters: 
 *   @param cmp - pointer to a valid compare function
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  BST_t* - pointer to a tree on success, NULL on fail 
 */
BST_t* BSTCreate(bst_cmp_t cmp);


/**
 * Function Name: BSTDestroy    
 * 
 * Description:
 *   Frees the tree's memory.
 * 
 * Parameters: 
 *   @param tree - pointer to a valid BST
 * 
 *  Space Complexity: O(1) 
 *  Time Complexity: O(n) 
 * 
 */
void BSTDestroy(BST_t* tree);


/**
 * Function Name: BSTInsert
 * 
 * Description:
 *   Insert new element in the BST.
 * 
 * Parameters:
 *   @param tree - pointer to a valid BST
 *   @param data - data to insert
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: WC: O(n) AC: O(log n) 
 * 
 * Returns:
 *   bst_iterator_t - returns Iterrator to inserted element on success, 
 *                    BSTEnd() on failure
 */
bst_iterator_t BSTInsert(BST_t* tree, const void* data); 


/**
 * Function Name: BSTRemove
 * 
 * Description:
 *   Removes element in the BST that equals in value to the data.
 * 
 * Parameters:
 *   @param tree - pointer to a valid BST
 *   @param data - data to remove
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: WC: O(n) AC: O(log n) 
 * 
 * Returns:
 *   void*  - the removed element
 */
void* BSTRemove(bst_iterator_t to_remove);


/**
 * Function Name: BSTIsEmpty
 * 
 * Description:
 *   Checking whether the BST is empty
 * 
 * Parameters:
 *   @param tree - pointer to a valid BST.
 *   
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *   1 if tree is empty, 0 otherwise.
 */
int BSTIsEmpty(const BST_t* tree);

/**
 * Function Name: BSTSize
 * 
 * Description:
 *   Counts the amount of elements in BST
 * 
 * Parameters:
 *   @param tree - pointer to a valid BST.
 *   
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 *
 * Returns:
 *   Amount of elements in tree 
 */
size_t BSTSize(const BST_t* tree);


/**
 * Function Name: BSTBegin
 * 
 * Description:
 *   The function returns the minimal element in the tree
 * 
 * Parameters:
 *   @param tree - pointer to a valid BST.
 * 
 * Space Complexity: O(1)
 * Time Complexity: WC: O(n) AC: O(log n) 
 * 
 * Returns:
 *   bst_iterator_t - returns the iterator of the first element in the 
 *					  tree, or BSTEnd() if empty.
 *
 */
bst_iterator_t BSTBegin(const BST_t* tree);


/**
 * Function Name: BSTEnd
 * 
 * Description:
 *   The function returns the one after last maximal valid element
 * 
 * Parameters:
 *   @param tree - pointer to a valid BST.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   bst_iterator_t - iterator to one after last maximal valid BST element (invalid)
 * 
 */
bst_iterator_t BSTEnd(const BST_t* tree);


/**
 * Function Name: BSTNext
 * 
 * Description:
 *   The function returns the next element of the BST
 * 
 * Parameters:
 *   @param current - iterator of valid BST element
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: WC: O(n), Amortized: O(1)
 *
 * Returns:
 *   bst_iterator_t - iterator for the next element in the BST
 * 
 */
bst_iterator_t BSTNext(bst_iterator_t current);


/**
 * Function Name: BSTPrev
 * 
 * Description:
 *   The function returns the previous element of the BST
 * 
 * Parameters:
 *   @param current - iterator of valid BST element
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: WC: O(n), Amortized: O(1)
 *
 * Returns:
 *   bst_iterator_t - iterator for the previous element in the BST
 * 
 */
bst_iterator_t BSTPrev(bst_iterator_t current);


/**
 * Function Name: BSTGetData
 * 
 * Description:
 *   Get the data from the BST iterator
 * 
 * Parameters:
 *   @param current - iterator of valid BST element
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *   void* - returns the data of the current BST element.
 * 
 */ 
void* BSTGetData(bst_iterator_t current);


/**
 * Function Name: BSTIsSameIter
 * 
 * Description:
 *   Compares 2 iterators
 * 
 * Parameters:
 *   @param cmp1 - first BST's iterator for the comparision.
 *   @param cmp2 - second BST's iterator for the comparision.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   int - Returns false (0) iff the iterators aren't equal
 * 
 */
int BSTIsSameIter(bst_iterator_t cmp1, bst_iterator_t cmp2);


/**
 * Function Name: BSTFind
 * 
 * Description:
 *   The function find a BST's element the tree 
 * 
 * Parameters:
 *   @param tree - pointer to a valid BST.
 *   @param param - The comparison param that is used in the match function
 *
 *  Space Complexity: O(1)
 *  Time Complexity: WC: O(n) AC: O(log n) 
 * 
 * Returns:
 *   bst_iterator_t - Returns the iterator or BSTEnd() if fails.
 * 
 */
bst_iterator_t BSTFind(const BST_t* tree, void* param);
					   

/**
 * Function Name: BSTForEach
 * 
 * Description:
 *   The function operates on BST's iterators by operation function, in range of
 *	   from first indicated iterator to second indicated iterator.
 * 
 * Parameters:
 *	 @param from - BST's iterator from which the user wants to operate. 
 *   @param to - BST's iterator to which the user wants to operate.
 *   @param callback - the operation function which the user specified, 
 *   @param param - pointer to the param of the op function.
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(n) 
 * 
 * Returns:
 *   int - returns 0 on success, 1 on failure
 * 
 */
int BSTForEach(bst_iterator_t from, bst_iterator_t to, bst_callback_t callback, void* param);  


#endif /* __BST_H__ */