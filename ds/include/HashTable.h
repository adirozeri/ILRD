#ifndef __HASHTABLE_H__
#define __HASHTABLE_H__

#include <stddef.h>
#include "DLL.h"

typedef struct HashTable hash_table_t;



typedef size_t (*hash_func_t)(const void* key);
/* matching data, given key Returns:  1 if True , 0 if False  */
typedef int (*hash_is_match_t)(const void* data, const void* key, void* param);
/* An operation function. Returns:  0 - on success, 1 otherwise  */
typedef int (*hash_callback_t) (void* data, void* param);


/**
 * Name: HashCreate
 * 
 * Description:
 *   Create a hash table
 *
 * Parameters: 
 *   @param capacity - number of buckets in the hash table
 *   @param hash_func - pointer to a valid hash function
 *   @param cmp - pointer to a valid compare function
 *
 *  Space Complexity: O(n)
 *  Time Complexity: O(n)
 *
 * Returns:
 *  hash_t* - pointer to a hash table on success, NULL on fail
 */
hash_table_t* HashTableCreate(size_t capacity, hash_func_t hash_func, hash_is_match_t is_match);


/**
 * Name: HashDestroy
 * 
 * Description:
 *   Frees the hash table memory
 *
 * Parameters: 
 *   @param hash - pointer to a valid hash table
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 *
 * Returns:
 *  void
 */
void HashTableDestroy(hash_table_t* table);


/**
 * Name: HashInsert
 * 
 * Description:
 *   Insert new element in the hash table
 *
 * Parameters: 
 *   @param hash - pointer to a valid hash table
 *   @param key - key for hashing
 *   @param data - data to insert
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  0 for successful insertion, 1 otherwise
 */
int HashTableInsert(hash_table_t* table, const void* key, const void* value);


/**
 * Name: HashRemove
 * 
 * Description:
 *   Removes element from the hash table
 *
 * Parameters: 
 *   @param hash - pointer to a valid hash table
 *   @param key - key to find and remove
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  void* - pointer to removed data, NULL if not found
 * 
 * n     1   A.C Time: 1
 * 
 * 
 */
void* HashTableRemove(hash_table_t* table, const void* key, void* param);


/**
 * Name: HashFind
 * 
 * Description:
 *   Finds and returns the data in the hash table
 *
 * Parameters: 
 *   @param hash - pointer to a valid hash table
 *   @param key - key to search for
 * 
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *  void* - the data, NULL if not found
 * 
 *n     1   A.C Time: 1
 */
void* HashTableFind(const hash_table_t* table, const void* key, void* param);


/**
 * Name: HashSize
 * 
 * Description:
 *   Amount of elements in the hash table
 *
 * Parameters: 
 *   @param hash - pointer to a valid hash table
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 *
 * Returns:
 *  size_t number of elements in hash table
 */
size_t HashTableSize(const hash_table_t* table);


/**
 * Name: HashIsEmpty
 * 
 * Description:
 *   Checking whether the hash table is empty
 *
 * Parameters: 
 *   @param hash - pointer to a valid hash table
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 *
 * Returns:
 *   1 if hash table is empty, 0 otherwise
 */
int HashTableIsEmpty(const hash_table_t* table);


/**
 * Name: HashForEach
 * 
 * Description:
 *   The function traverses the hash table.on each element the callback function will be invoked.
 *
 * Parameters: 
 *   @param hash - pointer to a valid hash table
 *   @param callback - the operation function which the user specified
 *   @param param - pointer to the param of the callback function
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 *
 * Returns:
 *   int - returns 0 on success, 1 otherwise
 */
int HashTableForEach(hash_table_t* table, hash_callback_t callback, void* param);

double HashTableLoad(hash_table_t* htable);

double HashTableSD(hash_table_t* htable);

#endif /* __HASHTABLE_H__ */

/* 

Dup case:
1. error state (check)
2. override \ update (API change, breaking changes)
3. Undefined Behavior - Not Allowed     <------------------------------- Do this
4. accept it - map -> multimap

*/