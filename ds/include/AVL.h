#ifndef __AVL_H__
#define __AVL_H__

#include <stddef.h> /* size_t */

typedef enum 
{
	PRE_ORDER,
    IN_ORDER, 
    POST_ORDER
} traversal_t;

typedef int (*avl_cmp_t)(const void* data1, const void* data2);

/* 
 * An operation function. Must keep tree's order. 
 * Returns: 0 - on success 
 */
typedef int (*avl_callback_t)(void* data, void* param);

typedef struct AVL avl_t;

/**
 * Name: AVLCreate
 * 
 * Description:
 *   Create an AVL tree
 *
 * Parameters: 
 *   @param cmp - pointer to a valid compare function
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  avl_t* - pointer to a AVL tree on success, NULL on fail
 */
avl_t* AVLCreate(avl_cmp_t cmp);

/**
 * Name: AVLDestroy
 * 
 * Description:
 *   Frees the tree's memory.
 *
 * Parameters: 
 *   @param tree - pointer to a valid AVL
 *
 *  Space Complexity: O(logn)
 *  Time Complexity: O(n)
 *
 * Returns:
 *  void
 */
void AVLDestroy(avl_t* tree);

/**
 * Name: AVLInsert
 * 
 * Description:
 *   Insert new non existing element in the AVL according to the compare function.
 *
 * Parameters: 
 *   @param tree - pointer to a valid AVL
 *   @param data - data to insert
 *
 *  Space Complexity: O(logn)
 *  Time Complexity: O(logn) 
 *
 * Returns:
 *  0 for successful insertion, 1 otherwise
 */
int AVLInsert(avl_t* tree, const void* data);

/**
 * Name: AVLRemove
 * 
 * Description:
 *   Removes element in the AVL that equals in value to the data according to cmp.
 *
 * Parameters: 
 *   @param tree - pointer to a valid AVL
 *   @param data - data to remove according to cmp function
 *
 *  Space Complexity: O(logn)
 *  Time Complexity: O(logn)
 *
 * Returns:
 *  void
 */
void* AVLRemove(avl_t* tree, void* data);

/**
 * Name: AVLHeight
 * 
 * Description: Height of the tree 
 *   
 *
 * Parameters: 
 *   @param tree - pointer to a valid AVL
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  size_t representing height of tree
 */
size_t AVLHeight(const avl_t* tree);

/**
 * Name: AVLSize
 * 
 * Description:
 *   Amount of elements in the tree
 *
 * Parameters: 
 *   @param tree - pointer to a valid AVL
 *
 *  Space Complexity: O(logn)
 *  Time Complexity: O(n)
 *
 * Returns:
 *  size_t number of elements in tree
 */
size_t AVLSize(const avl_t* tree);

/**
 * Name: AVLIsEmpty
 * 
 * Description:
 *   Checking whether the AVL is empty
 *
 * Parameters: 
 *   @param tree - pointer to a valid AVL
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *   1 if tree is empty, 0 otherwise.
 */
int AVLIsEmpty(const avl_t* tree);

/**
 * Name: AVLFind
 * 
 * Description:
 *   The function finds and returns the data in the AVL
 *
 * Parameters: 
 *   @param tree - pointer to a valid AVL
 *   @param data - The comparison data that is used in the match function
 * 
 *  Space Complexity: O(logn)
 *  Time Complexity: O(logn)
 *
 * Returns:
 *  void* - the data structure, NULL if not found
 */
void* AVLFind(const avl_t* tree, const void* data);

/**
 * Name: AVLForEach
 * 
 * Description:
 *   The function traverses the tree according to the order provided (pre\in\post)
 *   on each node along the way the callback function will be invoked
 *
 * Parameters: 
 *   @param tree - pointer to a valid AVL
 *   @param order - traversal order (INORDER, PREORDER, or POSTORDER)
 *   @param callback - the operation function which the user specified
 *   @param param - pointer to the param of the op function
 *
 *  Space Complexity: O(logn)
 *  Time Complexity: O(n)
 *
 * Returns:
 *   int - returns 0 on success, 1 otherwise
 */
int AVLForEach(avl_t* tree, avl_callback_t callback, traversal_t order, void* param);

/*
 * Name: BSTInsertRec
 * 
 * Description:
 *   Inserts element into tree without balancing (BST insertion for testing).
 *
 * Parameters: 
 *   @param tree - pointer to a valid AVL tree
 *   @param data - pointer to data to insert
 *
 * Returns:
 *   0 on success, 1 on failure
 */
int BSTInsertRec(avl_t* tree, const void* data);

/*
 * Name: BSTRemoveRec
 * 
 * Description:
 *   Removes element from tree without balancing (BST removal for testing).
 *
 * Parameters: 
 *   @param tree - pointer to a valid AVL tree
 *   @param data - pointer to data to remove
 *
 * Returns:
 *   void* - pointer to removed data, NULL if not found
 */
void* BSTRemoveRec(avl_t* tree, void* data);
#endif /* __AVL_H__ */