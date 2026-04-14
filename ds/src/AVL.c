
/******************************************************************************
File: AVL.c
Name: Adir Ozeri
Date: 30-11-2025
Reviewer: Ayal
******************************************************************************/

#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */

#include "AVL.h"

typedef struct AVLNode avl_node_t;
struct AVL{
	avl_node_t* root;
	avl_cmp_t cmp;
};

struct AVLNode{
	void* data;
	size_t height;
	avl_node_t* left;
	avl_node_t* right;
};

#define SUCCESS 0
#define FAILURE 1

#define TOTAL_ORDERS 3

#define NULL_NODE_HEIGHT 0
#define LEAF_NODE_HEIGHT 1

#define NODE_HEIGHT(node) (NULL == node) ? (NULL_NODE_HEIGHT) : (node->height)
#define MAX(a,b) ((a)<(b) ? (b) : (a))


#define VERBOSE 0
#if VERBOSE
    #define Printf printf
#else
    #define Printf if(0) printf
#endif

typedef int (*order_func_t)(avl_node_t* curr, avl_callback_t callback, void* param);

static int AVLPreOrder(avl_node_t* curr, avl_callback_t callback, void* param);
static int AVLInOrder(avl_node_t* curr, avl_callback_t callback, void* param);
static int AVLPostOrder(avl_node_t* curr, avl_callback_t callback, void* param);

static avl_node_t* AVLInsertRecursively(avl_node_t* curr, avl_node_t* to_insert, avl_cmp_t cmp);
static void AVLPostOrderDestroy(avl_node_t* curr);
static avl_node_t* AVLBalanceTree(avl_node_t* curr);
static int BalanceFactor(avl_node_t* node);
static avl_node_t* AVLRemoveRecursively(avl_node_t* curr, const void* to_remove, avl_cmp_t cmp, void** return_data);
static void* AVLFindRecursively(avl_node_t* curr, const void* data, avl_cmp_t cmp);
static int Counter(void* data, void* param);
static avl_node_t* GetMinNode(avl_node_t* curr);
static avl_node_t* BSTInsertRecursively(avl_node_t* curr, avl_node_t* to_insert, avl_cmp_t cmp);
static avl_node_t* BSTRemoveRecursively(avl_node_t* curr, const void* to_remove, avl_cmp_t cmp, void** return_data);

order_func_t order_lut[TOTAL_ORDERS] = {AVLPreOrder, AVLInOrder, AVLPostOrder};

/**************************************************AVLCreate**************************************************/
avl_t* AVLCreate(avl_cmp_t cmp)
{
	avl_t* tree = NULL;
	
	assert(cmp);
	
	tree = (avl_t*)malloc(sizeof(avl_t));
	if (NULL == tree)
	{
		return NULL;
	}
	tree->root = NULL;
	tree->cmp = cmp;
	
	return tree;
}

/**************************************************AVLDestroy**************************************************/
void AVLDestroy(avl_t* tree)
{
	avl_node_t* curr = NULL;
	
	assert(tree);
	
	curr = tree->root;
	if (NULL != curr)
	{
		AVLPostOrderDestroy(curr);
	}
	
	free(tree);	
}

/**************************************************AVLInsert**************************************************/
int AVLInsert(avl_t* tree, const void* data)
{
	avl_node_t* new_node = NULL;

	assert(tree);
	assert(tree->cmp);

	new_node = (avl_node_t*)malloc(sizeof(avl_node_t));
	if (NULL == new_node)
	{
		return FAILURE;
	}

	new_node->data = (void*)data;
	new_node->height = LEAF_NODE_HEIGHT;
	new_node->left = NULL;
	new_node->right = NULL;

	if (NULL == tree->root)
	{
		tree->root = new_node;
		return SUCCESS;
	}
	tree->root = AVLInsertRecursively(tree->root, new_node, tree->cmp);

	return SUCCESS;
}

int BSTInsertRec(avl_t* tree, const void* data)
{
	avl_node_t* new_node = NULL;

	assert(tree);
	assert(tree->cmp);

	new_node = (avl_node_t*)malloc(sizeof(avl_node_t));
	if (NULL == new_node)
	{
		return FAILURE;
	}

	new_node->data = (void*)data;
	new_node->height = LEAF_NODE_HEIGHT;
	new_node->left = NULL;
	new_node->right = NULL;

	if (NULL == tree->root)
	{
		tree->root = new_node;
		return SUCCESS;
	} 
	tree->root = BSTInsertRecursively(tree->root, new_node, tree->cmp);

	return SUCCESS;
}

/**************************************************BSTRemove**************************************************/
void* AVLRemove(avl_t* tree, void* data)
{
	void* data_to_return = NULL;

	assert(tree);
	assert(tree->cmp);
	assert(data);
	
	tree->root = AVLRemoveRecursively(tree->root, data, tree->cmp, &data_to_return);

	return data_to_return;
}

void* BSTRemoveRec(avl_t* tree, void* data)
{
	void* data_to_return = NULL;

	assert(tree);
	assert(tree->cmp);
	assert(data);

	tree->root = BSTRemoveRecursively(tree->root, data, tree->cmp, &data_to_return);

	return data_to_return;
}


/**************************************************AVLHeight**************************************************/
size_t AVLHeight(const avl_t* tree)
{
	assert(tree);
	
	if (NULL == tree->root)
	{
		return 0;
	}
	
	return tree->root->height;
}

/**************************************************AVLSize**************************************************/

size_t AVLSize(const avl_t* tree)
{
	size_t size = 0;

	assert(tree);

	if (NULL == tree->root)
	{
		return 0;
	}

	AVLForEach((avl_t*)tree, Counter, IN_ORDER, &size);
	
	return size;
}

/**************************************************AVLIsEmpty**************************************************/
int AVLIsEmpty(const avl_t* tree)
{
	assert(tree);

	return NULL == tree->root;
}

/**************************************************AVLFind**************************************************/
void* AVLFind(const avl_t* tree, const void* data)
{
	assert(tree);
	
	if (NULL == tree->root)
	{
		return NULL;
	}

	return AVLFindRecursively(tree->root, data, tree->cmp);
}



/**************************************************AVLForEach**************************************************/

int AVLForEach(avl_t* tree, avl_callback_t callback, traversal_t order, void* param)
{
	assert(tree);
    assert(callback);
	assert(0 <= order || order <= TOTAL_ORDERS);    
    if (NULL == tree->root)
    {
        return SUCCESS;
    }
    
    return order_lut[order](tree->root, callback, param);
}
/****************************************************************************************************/

static int AVLPostOrder(avl_node_t* curr, avl_callback_t callback, void* param)
{
	int status = 0;
	
	assert(curr);
	assert(callback);

	if ((NULL != curr->left))
	{
		status = AVLPostOrder(curr->left, callback, param);
        if (SUCCESS != status)
        {
            return status;
        }
	}

	if ((NULL != curr->right))
	{
		status = AVLPostOrder(curr->right, callback, param);
        if (SUCCESS != status)
        {
            return status;
        }
	}
	
	return callback(curr->data, param);
}

static int AVLPreOrder(avl_node_t* curr, avl_callback_t callback, void* param)
{
	int status = 0;

	assert(curr);
	assert(callback);

	status = callback(curr->data, param);
	if (SUCCESS != status)
	{
		return status;
	}

	if ((NULL != curr->left))
	{
		status = AVLPreOrder(curr->left, callback, param);
		if (SUCCESS != status)
		{
			return status;
		}
	}

	if ((NULL != curr->right))
	{
		status = AVLPreOrder(curr->right, callback, param);
        if (SUCCESS != status)
        {
            return status;
        }
	}
	
	return SUCCESS;
	
}

static int AVLInOrder(avl_node_t* curr, avl_callback_t callback, void* param)
{
	int status = 0;

	assert(curr);
	assert(callback);

	if (NULL != curr->left)
    {
        status = AVLInOrder(curr->left, callback, param);
        if (SUCCESS != status)
        {
            return status;
        }
    }
    
    status = callback(curr->data, param);
    if (SUCCESS != status)
    {
        return status;
    }
    
    if (NULL != curr->right)
    {
        status = AVLInOrder(curr->right, callback, param);
        if (SUCCESS != status)
        {
            return status;
        }
    }
    
    return SUCCESS;
}

static void AVLPostOrderDestroy(avl_node_t* curr)
{
	assert(curr);
	
	if ((NULL != curr->left))
	{
		AVLPostOrderDestroy(curr->left);
		curr->left = NULL;
	}

	if ((NULL != curr->right))
	{
		AVLPostOrderDestroy(curr->right);
		curr->right = NULL;
	}

	free(curr);
}

static avl_node_t* AVLInsertRecursively(avl_node_t* curr, avl_node_t* to_insert, avl_cmp_t cmp)
{
	int val = 0;

	assert(to_insert);
	assert(cmp);
	
	if (NULL == curr)
	{
		return to_insert;
	}
	
	val = cmp(curr->data, to_insert->data);
	
	if(val > 0)
	{
		curr->left = AVLInsertRecursively(curr->left,  to_insert, cmp);
	}
	else if(val < 0)
	{
		curr->right = AVLInsertRecursively(curr->right,  to_insert, cmp);
	}
	else
	{
		assert(NULL);
	}

	curr->height = 1 + MAX(NODE_HEIGHT(curr->left), NODE_HEIGHT(curr->right));
	
	return AVLBalanceTree(curr);
}

static avl_node_t* BSTInsertRecursively(avl_node_t* curr, avl_node_t* to_insert, avl_cmp_t cmp)
{
	int val = 0;
	
	assert(to_insert);
	assert(cmp);
	
	if (NULL == curr)
	{
		return to_insert;
	}
	
	val = cmp(curr->data, to_insert->data);

	if(val > 0)
	{
		curr->left = BSTInsertRecursively(curr->left,  to_insert, cmp);
	}
	else if(val < 0)
	{
		curr->right = BSTInsertRecursively(curr->right,  to_insert, cmp);
	}
	else
	{
		assert(NULL);
	}
	
	return curr;
}

static avl_node_t* AVLRemoveRecursively(avl_node_t* curr, const void* to_remove, avl_cmp_t cmp, void** return_data)
{
	int val = 0;
	avl_node_t* tmp = NULL;
	void* tmp_data = NULL;

	assert(to_remove);
	assert(cmp);

	if (curr == NULL)
	{
		return NULL;
	}
	val = cmp(curr->data, to_remove);

	if(val > 0)
	{
		curr->left = AVLRemoveRecursively(curr->left, (void*)to_remove, cmp, return_data);
	}
	else if (val < 0)
	{
		
		curr->right = AVLRemoveRecursively(curr->right, (void*)to_remove, cmp, return_data);
	}
	else
	{
		*return_data = curr->data;
		if (NULL != curr->left && NULL != curr->right)
		{
			tmp = GetMinNode(curr->right);
			tmp_data = curr->data;
			curr->data = tmp->data;
			tmp->data = tmp_data;
			curr->right = AVLRemoveRecursively(curr->right, (void*)tmp->data, cmp, &tmp_data);
		}

		else
		{	
			tmp = (NULL == (curr->left)) ? (curr->right) : (curr->left);
			free(curr);
			return tmp;
		}
	}
	curr->height = 1 + MAX(NODE_HEIGHT(curr->left), NODE_HEIGHT(curr->right));

	return AVLBalanceTree(curr);

}

static avl_node_t* BSTRemoveRecursively(avl_node_t* curr, const void* to_remove, avl_cmp_t cmp, void** return_data)
{
	int val = 0;

	avl_node_t* tmp = NULL;
	void* tmp_data = NULL;

	assert(to_remove);
	assert(cmp);

	if (curr == NULL)
	{
		return NULL;
	}

	val = cmp(curr->data, to_remove);

	if(val > 0)
	{
		curr->left = BSTRemoveRecursively(curr->left, (void*)to_remove, cmp, return_data);
	}
	else if (val < 0)
	{
		
		curr->right = BSTRemoveRecursively(curr->right, (void*)to_remove, cmp, return_data);
	}

	else
	{
		*return_data = curr->data;
		if (NULL != curr->left && NULL != curr->right)
		{
			tmp = GetMinNode(curr->right);
			tmp_data = curr->data;
			curr->data = tmp->data;
			tmp->data = tmp_data;
			curr->right = BSTRemoveRecursively(curr->right, (void*)tmp->data, cmp, &tmp_data);
		}

		else
		{	
			tmp = (NULL == (curr->left)) ? (curr->right) : (curr->left);
			free(curr);
			return tmp;
		}
	}

	return curr;
}

static void* AVLFindRecursively(avl_node_t* curr, const void* data, avl_cmp_t cmp)
{
	int val = 0;

	if (curr == NULL)
	{
		return NULL;
	}

	val = cmp(curr->data, data);

	if (0 == val)
	{
		return curr->data;
	}
	if(val > 0)
	{
		return AVLFindRecursively(curr->left, (void*)data, cmp);
	}
	else
	{
		return AVLFindRecursively(curr->right, (void*)data, cmp);
	}

	return curr->data;
}

static avl_node_t* AVLRotateLeft(avl_node_t* curr)
{
	avl_node_t* tmp = NULL;
	
	assert(NULL != curr);

	tmp = curr->right;
	curr->right = tmp->left;
	tmp->left = curr;

	curr->height = 1 + MAX(NODE_HEIGHT(curr->left), NODE_HEIGHT(curr->right));
	tmp->height = 1 + MAX(NODE_HEIGHT(tmp->left), NODE_HEIGHT(tmp->right));

	return tmp;
	
}

static avl_node_t* AVLRotateRight(avl_node_t* curr)
{
	avl_node_t* tmp = NULL;
	
	assert(NULL != curr);

	tmp = curr->left;
	curr->left = tmp->right;
	tmp->right = curr;
	
	curr->height = 1 + MAX(NODE_HEIGHT(curr->left), NODE_HEIGHT(curr->right));
	tmp->height = 1 + MAX(NODE_HEIGHT(tmp->left), NODE_HEIGHT(tmp->right));

	return tmp;
	
}

static avl_node_t* AVLBalanceTree(avl_node_t* curr)
{
	if (BalanceFactor(curr) > 1)
	{
		if (BalanceFactor(curr->left) <0)
		{
			curr->left = AVLRotateLeft(curr->left);
		}
		return AVLRotateRight(curr);
	}
	if (BalanceFactor(curr) < -1)
	{
		if (BalanceFactor(curr->right) > 0)
		{
			curr->right = AVLRotateRight(curr->right);
		}
		return AVLRotateLeft(curr);
	}

	return curr;
}

static int BalanceFactor(avl_node_t* node)
{
	int left_height = 0;
	int right_height = 0;

	assert(node);

	left_height = node->left != NULL ? node->left->height : NULL_NODE_HEIGHT;
	right_height = node->right != NULL ? node->right->height : NULL_NODE_HEIGHT;

	return left_height - right_height;
}

static int Counter(void* data, void* param)
{
	(void)data;
	*(size_t*)param += 1;

	return 0;
}

static avl_node_t* GetMinNode(avl_node_t* curr)
{
	avl_node_t* current = curr;

    while (NULL != current->left)
	{
		current = current->left;
	}

    return current;
}
	