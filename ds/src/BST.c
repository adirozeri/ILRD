
/******************************************************************************
File: BST.c
Name: Adir Ozeri
Date: 23-11-2025
Reviewer: Daniel N.
******************************************************************************/

#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */

#include "BST.h"

#define SUCCESS 0
#define FAILURE 1
#define TRUE 1
#define DUMMYADRESS 0xDEADBEEF
#define ISDUMMY(data) ((size_t)data == DUMMYADRESS)
#define LEFT  1
#define RIGHT 2

static int IsLeftChild(bst_node_t* node);
static void UpdateParent(bst_node_t* node, bst_node_t* new_child);
struct BST{
	bst_node_t* root;
	bst_cmp_t cmp;
};

struct BSTNode{
	void* data;
	bst_node_t* parent;
	bst_node_t* left;
	bst_node_t* right;	
};

/**************************************************BSTCreate**************************************************/
BST_t* BSTCreate(bst_cmp_t cmp)
{
	BST_t* tree = NULL;
	bst_node_t* dummy = NULL;
	
	assert(cmp);
	
	tree = (BST_t*)malloc(sizeof(BST_t));
	if (NULL == tree)
	{
		return NULL;
	}
	
	dummy = (bst_node_t*)malloc(sizeof(bst_node_t));
	if (NULL == dummy)
	{
		free(tree);
		return NULL;
	}
	
	dummy->data = (void*)0xDEADBEEF;
	dummy->parent = NULL;
	dummy->left = NULL;
	dummy->right = NULL;
	
	tree->root = dummy;
	tree->cmp = cmp;
	
	return tree;
}

/**************************************************BSTDestroy**************************************************/
void BSTDestroy(BST_t* tree)
{
	bst_node_t* curr = NULL;
	bst_node_t* parent = NULL;
	
	assert(tree);
	
	curr = tree->root->left;
	
	while (curr != NULL && !ISDUMMY(curr->data))
	{
		if (NULL != curr->left)
		{
			curr = curr->left;
			continue;
		}
		if (NULL != curr->right)
		{
			curr = curr->right;
			continue;
		}
		
		parent = curr->parent;
		UpdateParent(curr, NULL);

		free(curr);
		curr = parent;
	}
	free(tree->root);
	free(tree);	
}

/**************************************************BSTInsert**************************************************/
bst_iterator_t BSTInsert(BST_t* tree, const void* data)
{
	bst_iterator_t new_node_iter = {0};
	bst_iterator_t curr = {0};
	bst_node_t* new_node = NULL;
	bst_node_t* parent = NULL;
	int side = LEFT;
	int val = 0;
	
	assert(tree);
	
	new_node = (bst_node_t*)malloc(sizeof(bst_node_t));
	if (NULL == new_node)
	{
		return BSTEnd(tree);
	}
	curr.node = tree->root->left;
	parent = tree->root;
	
	while (NULL != curr.node)
	{
		val = tree->cmp(BSTGetData(curr),(void*)data);
		parent = curr.node;
		
		if (val >= 0)
		{
			curr.node = curr.node->left;
			side = LEFT;
		}
		else
		{
			curr.node = curr.node->right;
			side = RIGHT;
		}
	}
	
	
	if (LEFT == side)
	{
		parent->left = new_node;
	}
	else if (RIGHT == side)
	{
		parent->right = new_node;
	}
	
	new_node->data = (void*)data;
	new_node->parent = parent;
	new_node->left = NULL;
	new_node->right = NULL;
	
	new_node_iter.node = new_node;
	
	return new_node_iter;
}

/**************************************************BSTRemove**************************************************/
void* BSTRemove(bst_iterator_t to_remove)
{
	bst_node_t* curr = NULL;
	void* data = NULL;
	assert(!ISDUMMY(to_remove.node->data));
	
	data = to_remove.node->data;
	if (NULL == to_remove.node->left && NULL == to_remove.node->right)
	{
		UpdateParent(to_remove.node, NULL);
		free(to_remove.node);
		return data;
	}
	else if (NULL != to_remove.node->left && NULL != to_remove.node->right)
	{
		curr = to_remove.node->right;
		while (NULL != curr->left)
		{
			curr = curr->left;
		}
		to_remove.node->data = curr->data;
		if (NULL != curr->right)
		{
			curr->right->parent = curr->parent;
		}
		UpdateParent(curr, curr->right);
		free(curr);
		return data;
	}
	else
	{
		if (NULL != to_remove.node->left)
		{
			to_remove.node->left->parent = to_remove.node->parent;
			UpdateParent(to_remove.node, to_remove.node->left);
		}
		else
		{
			to_remove.node->right->parent = to_remove.node->parent;
			UpdateParent(to_remove.node, to_remove.node->right);
		}
		
		free(to_remove.node);
		return data;
	}
}

/**************************************************BSTIsEmpty**************************************************/
int BSTIsEmpty(const BST_t* tree)
{
	assert(tree);
	
	return NULL == tree->root->left;
}

/**************************************************BSTSize**************************************************/

size_t BSTSize(const BST_t* tree)
{
	bst_iterator_t curr = {0};
	size_t size = 0;
	assert(tree);
	
	curr = BSTBegin(tree);
	
	while (!ISDUMMY(curr.node->data))
	{
		curr = BSTNext(curr);
		++size;
	}
	return size;
}

/**************************************************BSTBegin**************************************************/
bst_iterator_t BSTBegin(const BST_t* tree)
{
	bst_iterator_t curr;
	
	assert(tree);
	
	curr.node = tree->root;
	
	while (NULL != curr.node->left)
	{
		curr.node = curr.node->left;
	}
	
	return curr;
}

/**************************************************BSTEnd**************************************************/
bst_iterator_t BSTEnd(const BST_t* tree)
{
	bst_iterator_t iter = {0};
	
	assert(NULL != tree);
	
	iter.node = tree->root;
	
	return iter;

}

/**************************************************BSTNext**************************************************/
bst_iterator_t BSTNext(bst_iterator_t current)
{
	bst_node_t* curr = NULL;
	curr = current.node;
	
	if (NULL != curr->right)
	{
		curr = curr->right;
		while (NULL != curr->left)
		{
			curr = curr->left;
		}
	}
	else
	{
		while (!IsLeftChild(curr))
		{
			curr = curr->parent;
		}
		curr = curr->parent;
	}
	
	current.node = curr;
	return current;
}

/**************************************************BSTPrev**************************************************/
bst_iterator_t BSTPrev(bst_iterator_t current)
{
	bst_node_t* curr = NULL;
	curr = current.node;
	
	if (NULL != curr->left)
	{
		curr = curr->left;
		while (NULL != curr->right)
		{
			curr = curr->right;
		}
	}
	else
	{
		while (IsLeftChild(curr))
		{
			curr = curr->parent;
		}
		curr = curr->parent;
	}
	
	current.node = curr;
	return current;
}

/**************************************************BSTGetData**************************************************/
void* BSTGetData(bst_iterator_t current)
{
	assert(current.node);
	assert(!ISDUMMY(current.node->data));
	
	return current.node->data;
}

/**************************************************BSTIsSameIter**************************************************/
int BSTIsSameIter(bst_iterator_t cmp1, bst_iterator_t cmp2)
{
	
	return cmp1.node == cmp2.node;
}

/**************************************************bstFind**************************************************/
bst_iterator_t BSTFind(const BST_t* tree, void* param)
{
	bst_iterator_t curr = {0};
	int val = 0;
	bst_cmp_t cmp_f = NULL;
	
	assert(tree);
	
	curr.node = tree->root->left;
	cmp_f = tree->cmp;
	
	while (curr.node != NULL)
	{
		val = cmp_f(BSTGetData(curr), param);
		if (val > 0)
		{
			curr.node = curr.node->left;
		}
		else if (val < 0)
		{
			curr.node = curr.node->right;
		}
		else
		{
			return curr;
		}
	}
	
	return BSTEnd(tree);
	
	
}

/**************************************************BSTForEach**************************************************/
int BSTForEach(bst_iterator_t from, bst_iterator_t to, bst_callback_t callback, void* param) 
{
	int val = 0;
	while ((!BSTIsSameIter(from, to)) && (val == 0))
	{
		val = callback(BSTGetData(from), param);
		from = BSTNext(from);
	}
	
	return val;
	
	
}

static int IsLeftChild(bst_node_t* node)
{
	bst_iterator_t left_child = {0};
	bst_iterator_t parent = {0};
	
	left_child.node = node->parent->left;
	parent.node = node;
	
	return BSTIsSameIter(left_child, parent);
}

static void UpdateParent(bst_node_t* node, bst_node_t* new_child)
{
	if (IsLeftChild(node))
		{
			node->parent->left = new_child;
		}
		else
		{
			node->parent->right = new_child;
		}
}
