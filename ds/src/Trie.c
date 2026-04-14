/******************************************************************************
File: Trie.c
Name: Adir Ozeri
Date: 08-12-2025
Reviewer: Daniel R
******************************************************************************/
#include <assert.h> /* assert */
#include <stdlib.h> /* malloc */
#include <string.h>
#include <math.h>

#include "Trie.h"

typedef enum
{
    SUCCESS = 0,
    FAILURE_WRONG_NET = 1,
    FAILURE_FULL = 2,
    FAILURE_ALLOC = 3,
    FAILURE_ALREADY_FREE = 4
};

#define FAILURE 1

#define TRUE 1
#define FALSE 0
#define MATCHED 0
#define NETWORK_ADDRESS 0

#define MAX_CHILDREN 2
#define LEFT_CHILD 0
#define RIGHT_CHILD 1
#define BIT_MASK 0x01

typedef struct TrieNode t_node_t;

struct TrieNode
{
    int is_full;
    t_node_t* children[MAX_CHILDREN];
};

struct Trie
{
    t_node_t* root;
    size_t num_bits;
};

/* Updates is_full flag based on children's status */
static void UpdateIsFull(t_node_t* node);

/* Allocates and initializes a new trie node */
static t_node_t* CreateNewNode(void);

/* Recursively inserts IP into trie */
static int InsertHelper(trie_t* trie, t_node_t* curr, unsigned int ip, size_t curr_level, unsigned int* out_ip);

/* Recursively prints trie structure */
static void PrintTrieHelper(trie_t* trie, t_node_t* curr_node, int curr_val, int curr_hight);

/* Recursively destroys trie nodes */
static void TrieDestroyHelper(t_node_t* curr_node);

/* Allocates minimum available IP address */
static int AllocateMin(trie_t* trie, t_node_t* curr, size_t curr_level, unsigned int* out_int);

/* Recursively removes IP from trie */
int TrieRemoveHelper(trie_t* trie, int ip, t_node_t* curr_node, size_t curr_level);

/* Recursively counts allocated IPs */
static void TrieAllocCountHelper(const trie_t* trie, t_node_t* curr_node, int curr_val, int curr_hight, size_t* count);


trie_t* TrieCreate(size_t num_bits)
{
    size_t i = 0;
    trie_t* trie = NULL;
    
    trie = malloc(sizeof(trie_t));
    if (NULL == trie)
    {
        return NULL;
    }
    
    trie->num_bits = num_bits;
    trie->root = malloc(sizeof(t_node_t));
    
    if (NULL == trie->root)
    {
        free(trie);
        return NULL;
    }
     
    trie->root->is_full = FALSE;

    for (i = 0; i < MAX_CHILDREN; ++i)
    {
        trie->root->children[i] = NULL;
    }
    
    return trie;
}


int TrieInsert(trie_t* trie, const unsigned int ip, unsigned int* out_ip)
{
    int status = 0;

    assert(NULL != trie);
    assert(NULL != out_ip);

    *out_ip = 0;

    if (NETWORK_ADDRESS == ip)
    {
        return AllocateMin(trie, trie->root, 0, out_ip);
    }

    if (SUCCESS == InsertHelper(trie, trie->root, ip, 0, out_ip))
    {
        return SUCCESS;
    }

    *out_ip = 0;
    status = AllocateMin(trie, trie->root, 0, out_ip);

    return status;
}

static int InsertHelper(trie_t* trie, t_node_t* curr, unsigned int ip, size_t curr_level, unsigned int* out_ip)
{
    int status = 0;
    int bit = 0;
    
    assert(NULL != trie);
    assert(NULL != curr);
    assert(NULL != out_ip);

    if (TRUE == curr->is_full)
    {
        return FAILURE;
    }

    if (curr_level == trie->num_bits)
    {
        curr->is_full = TRUE;
        return SUCCESS;
    }

    bit = (ip >> (trie->num_bits - curr_level - 1)) & BIT_MASK;
    
    if (NULL == curr->children[bit])
    {
        curr->children[bit] = CreateNewNode();
        if (NULL == curr->children[bit])
        {
            return FAILURE_ALLOC;
        }
    }

    *out_ip += bit * pow(2, trie->num_bits - curr_level - 1);
    status = InsertHelper(trie, curr->children[bit], ip, ++curr_level, out_ip);

    if (SUCCESS == status)
    {
        UpdateIsFull(curr);
    }

    return status;
}

static t_node_t* CreateNewNode(void)
{
    size_t i = 0;
    t_node_t* node = NULL;
    
    node = malloc(sizeof(t_node_t));
    if (NULL == node)
    {
        return NULL;
    }
    
    node->is_full = FALSE;

    for (i = 0; i < MAX_CHILDREN; ++i)
    {
        node->children[i] = NULL;
    }

    return node;
}

static void UpdateIsFull(t_node_t* node)
{
    int is_left_full = 0;
    int is_right_full = 0;

    assert(NULL != node);

    is_left_full = (NULL == node->children[LEFT_CHILD]) ? FALSE : node->children[LEFT_CHILD]->is_full;
    is_right_full = (NULL == node->children[RIGHT_CHILD]) ? FALSE : node->children[RIGHT_CHILD]->is_full;

    node->is_full = is_left_full && is_right_full;
}

void PrintTrie(trie_t* trie)
{
    assert(NULL != trie);
    
    PrintTrieHelper(trie, trie->root, 0, 0);
}

static void PrintTrieHelper(trie_t* trie, t_node_t* curr_node, int curr_val, int curr_hight)
{
    assert(NULL != trie);

    if ((curr_hight == trie->num_bits) || (NULL == curr_node))
    {
        return;
    }

    if (NULL != curr_node->children[LEFT_CHILD])
    {
        PrintTrieHelper(trie, curr_node->children[LEFT_CHILD], curr_val, curr_hight + 1);
    }

    if (NULL != curr_node->children[RIGHT_CHILD])
    {
        curr_val += pow(2, trie->num_bits - curr_hight - 1);
        PrintTrieHelper(trie, curr_node->children[RIGHT_CHILD], curr_val, curr_hight + 1);
    }
}

void TrieDestroy(trie_t* trie)
{
    assert(NULL != trie);
    assert(NULL != trie->root);

    TrieDestroyHelper(trie->root);
    free(trie);
}

static void TrieDestroyHelper(t_node_t* curr_node)
{
    assert(NULL != curr_node);

    if ((NULL == curr_node->children[LEFT_CHILD]) && (NULL == curr_node->children[RIGHT_CHILD]))
    {
        free(curr_node);
        return;
    }
    
    if (NULL != curr_node->children[LEFT_CHILD])
    {
        TrieDestroyHelper(curr_node->children[LEFT_CHILD]);
    }

    if (NULL != curr_node->children[RIGHT_CHILD])
    {
        TrieDestroyHelper(curr_node->children[RIGHT_CHILD]);
    }

    free(curr_node);
}

static int AllocateMin(trie_t* trie, t_node_t* curr, size_t curr_level, unsigned int* out_ip)
{
    int status = 0;

    assert(NULL != trie);
    assert(NULL != curr);
    assert(NULL != out_ip);

    if (curr_level == trie->num_bits)
    {
        curr->is_full = TRUE;
        return SUCCESS;
    }

    if ((NULL == curr->children[LEFT_CHILD]) || (FALSE == curr->children[LEFT_CHILD]->is_full))
    {
        if (NULL == curr->children[LEFT_CHILD])
        {
            curr->children[LEFT_CHILD] = CreateNewNode();
            if (NULL == curr->children[LEFT_CHILD])
            {
                return FAILURE_ALLOC;
            }
        }
        
        status = AllocateMin(trie, curr->children[LEFT_CHILD], ++curr_level, out_ip);
    }
    else if ((NULL == curr->children[RIGHT_CHILD]) || (FALSE == curr->children[RIGHT_CHILD]->is_full))
    {
        if (NULL == curr->children[RIGHT_CHILD])
        {
            curr->children[RIGHT_CHILD] = CreateNewNode();
            if (NULL == curr->children[RIGHT_CHILD])
            {
                return FAILURE_ALLOC;
            }
        }

        *out_ip += pow(2, trie->num_bits - curr_level - 1);
        status = AllocateMin(trie, curr->children[RIGHT_CHILD], ++curr_level, out_ip);
    }
    else
    {
        return FAILURE_FULL;
    }

    if (SUCCESS == status)
    {
        UpdateIsFull(curr);
    }

    return status;
}

int TrieRemove(trie_t* trie, const unsigned int ip)
{
    assert(NULL != trie);
    assert(NULL != trie->root);
    
    return TrieRemoveHelper(trie, (int)ip, trie->root, 0);
}

int TrieRemoveHelper(trie_t* trie, int ip, t_node_t* curr_node, size_t curr_level)
{
    int bit = 0;
    int status = 0;

    assert(NULL != trie);
    assert(NULL != curr_node);

    if (curr_level == trie->num_bits)
    {
        return SUCCESS;
    }

    bit = (ip >> (trie->num_bits - curr_level - 1)) & BIT_MASK;

    if (NULL == curr_node->children[bit])
    {
        return FAILURE_ALREADY_FREE;
    }

    status = TrieRemoveHelper(trie, ip, curr_node->children[bit], ++curr_level);

    if (SUCCESS != status)
    {
        return status;
    }
    else
    {
        if ((NULL == curr_node->children[bit]->children[LEFT_CHILD]) && 
            (NULL == curr_node->children[bit]->children[RIGHT_CHILD]))
        {
            free(curr_node->children[bit]);
            curr_node->children[bit] = NULL;
        }

        UpdateIsFull(curr_node);
        return status;
    }
}

size_t TrieCount(const trie_t* trie)
{
    size_t count = 0;

    assert(NULL != trie);
    assert(NULL != trie->root);
    
    TrieAllocCountHelper(trie, trie->root, 0, 0, &count);

    return count;
}

static void TrieAllocCountHelper(const trie_t* trie, t_node_t* curr_node, int curr_val, int curr_hight, size_t* count)
{
    assert(NULL != trie);
    assert(NULL != count);

    if ((curr_hight == trie->num_bits) || (NULL == curr_node))
    {
        ++(*count);
        return;
    }

    if (NULL != curr_node->children[LEFT_CHILD])
    {
        TrieAllocCountHelper(trie, curr_node->children[LEFT_CHILD], curr_val, curr_hight + 1, count);
    }

    if (NULL != curr_node->children[RIGHT_CHILD])
    {
        curr_val += pow(2, trie->num_bits - curr_hight - 1);
        TrieAllocCountHelper(trie, curr_node->children[RIGHT_CHILD], curr_val, curr_hight + 1, count);
    }
}