/******************************************************************************
File: HashTable.c
Name: Adir Ozeri
Date: 03-12-2025
Reviewer: Daniel R.
******************************************************************************/


#include <stdlib.h> /* malloc */
#include <stdio.h> /* malloc */
#include <errno.h> /* errno */
#include <math.h>
#include <assert.h> /* assert */

#include "HashTable.h"
#include "DLL.h"

#define SUCCESS 0
#define FAILURE 1

#define TRUE 1
#define FALSE 0
struct HashTable
{
    dllist_t** buckets;
    hash_func_t hash_func;
    hash_is_match_t hash_is_match;
    size_t table_size;

};


typedef struct NewParamMatch
{
    void* new_key;
    void* new_param;
    hash_is_match_t new_func;
    
} new_param_match_t;

typedef struct NewParamCallback
{
    void* new_param;
    hash_callback_t new_func;
    
} new_param_callback_t;

static int wrapper_callback(const void* data, void* param);
static int wrapper_match(const void* data, const void* param);
static dll_iterator_t ReturnLocatoinAndData(const hash_table_t* table, const void* key, void* param, void** data);

hash_table_t* HashTableCreate(size_t capacity, hash_func_t hash_func, hash_is_match_t hash_is_match) 
{
    hash_table_t* table = NULL;
    size_t i = 0;
    
    assert(hash_func);
    assert(hash_is_match);
    assert(0 != capacity);

    table = malloc(sizeof(hash_table_t));
    if(NULL == table) 
    {
        return NULL;
    }
    
    table->buckets = malloc(capacity * sizeof(dllist_t*));
    if(NULL == table->buckets) 
    {
        free(table);
        return NULL;
    }
    
    for (i = 0; i < capacity; i++) 
    {
        table->buckets[i] = DLLCreate();
        if(NULL == table->buckets[i])
        {
            while(i > 0)
            {
                --i;
                DLLDestroy(table->buckets[i]);
            }
            free(table->buckets);
            free(table);
            return NULL;
        }
    }
    
    table->table_size = capacity;
    table->hash_func = hash_func;
    table->hash_is_match = hash_is_match;
    
    return table;
}

void HashTableDestroy(hash_table_t* table)
{
    size_t i = 0;

    assert(table);

    while (i < table->table_size)
    {
        if (NULL != table->buckets[i])
        {
            DLLDestroy(table->buckets[i]);
        }
        ++i;
    }
    free(table->buckets);
    free(table);

}

int HashTableInsert(hash_table_t* table, const void* key, const void* value)
{
    size_t curr_key = 0;
    assert(table);
    assert(value);
    assert(key);

    curr_key = table->hash_func(key) % table->table_size;
    /* printf("%s ",(char*)value); */
    if(DLLIsEqual(DLLEnd(table->buckets[curr_key]), DLLPushBack(table->buckets[curr_key], value)))
    {
        return FAILURE;
    }

    return SUCCESS;
}

void* HashTableRemove(hash_table_t* table, const void* key, void* param)
{   
    dll_iterator_t remove_loc = NULL;
    void* data_to_return = NULL;
    
    
    remove_loc = ReturnLocatoinAndData(table, key, param, &data_to_return);

    if (NULL == remove_loc)
    {

        return NULL;
    }
    DLLRemoveAt(remove_loc);

    return data_to_return;
}

void* HashTableFind(const hash_table_t* table, const void* key, void* param)
{
    dll_iterator_t found_iter = NULL;
    void* data_to_return = NULL;
    size_t curr_key = 0;
    dll_iterator_t begin = NULL;
    
    assert(table);
    assert(key);
    
    found_iter = ReturnLocatoinAndData(table, key, param, &data_to_return);
    /* printf("found is: %s\n", *(char*)DLLGetData(found_iter)); */
    if (NULL == found_iter)
    {
        return NULL;
    }

    curr_key = table->hash_func(key) % table->table_size;
    begin = DLLBegin(table->buckets[curr_key]);
    
    if (!DLLIsEqual(found_iter, begin))
    {
        DLLSplice(found_iter, DLLNext(found_iter), begin);
    }

    return data_to_return;
}

size_t HashTableSize(const hash_table_t* table)
{
    size_t i = 0;
    size_t total_size = 0;

    assert(table);

    while (i < table->table_size)
    {
        total_size += DLLSize(table->buckets[i]);
        ++i;
    }

    return total_size;
}

int HashTableIsEmpty(const hash_table_t* table)
{
    size_t i = 0;

    assert(table);

    while (i < table->table_size)
    {
        if(!DLLIsEmpty(table->buckets[i]))
        {
            return FALSE;
        }
        ++i;
    }

    return TRUE;
}

int HashTableForEach(hash_table_t* table, hash_callback_t callback, void* param)
{
    size_t i = 0;
    dll_iterator_t from = NULL;
    dll_iterator_t to = NULL;
    new_param_callback_t wrapper_param;
    
    assert(table);

    wrapper_param.new_func = callback;
    wrapper_param.new_param = param;

    while (i < table->table_size)
    {
        from = DLLBegin(table->buckets[i]);
        to = DLLEnd(table->buckets[i]);

        if (1 == DLLForEach(from, to, wrapper_callback, &wrapper_param))
        {
            return FAILURE;
        }
        ++i;
    }

    return SUCCESS;
}

static dll_iterator_t ReturnLocatoinAndData(const hash_table_t* table, const void* key, void* param, void** data)
{
    size_t curr_key = 0;
    dll_iterator_t from = NULL;
    dll_iterator_t to = NULL;
    void* fonud_loc = NULL;
    new_param_match_t wrapper_param;

    assert(table);
    assert(key);
    
    curr_key = table->hash_func(key) % table->table_size;
    from = DLLBegin(table->buckets[curr_key]);
    to = DLLEnd(table->buckets[curr_key]);
    
    wrapper_param.new_func = table->hash_is_match;
    wrapper_param.new_key = (void*)key;
    wrapper_param.new_param = param;
    fonud_loc = DLLFind(from, to, wrapper_match, &wrapper_param);
    if (to == fonud_loc)
    {
        return NULL;
    }
    *data = DLLGetData(fonud_loc);

    return fonud_loc;
}

static int wrapper_match(const void* data, const void* param)
{
    new_param_match_t* new_param = (new_param_match_t*)param;
    return !(new_param->new_func(data, new_param->new_key , new_param->new_param));
}

static int wrapper_callback(const void* data, void* param)
{
    new_param_callback_t* new_param = (new_param_callback_t*)param;
    return new_param->new_func((void*)data, new_param->new_param);
}

double HashTableLoad(hash_table_t* htable)
{
    assert(htable);

    return (float)HashTableSize(htable)/(float)htable->table_size;
}

double HashTableSD(hash_table_t* htable)
{
    size_t i = 0;
    double average = 0;
    double variance = 0;

    assert(htable);

    for (i = 0; i < htable->table_size; i++)
    {
        printf("bucket \t%ld size \t%ld\n", i, DLLSize(htable->buckets[i]));
        average += DLLSize(htable->buckets[i]);
    }

    average /= (float)htable->table_size;

    for (i = 0; i < htable->table_size; i++)
    {
        variance = (DLLSize(htable->buckets[i]) - average) * (DLLSize(htable->buckets[i]) - average);
    }

    return sqrt(variance / (double)htable->table_size);
}
