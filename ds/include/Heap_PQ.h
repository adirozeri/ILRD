#ifndef __HEAP_PQ_H__
#define __HEAP_PQ_H__


#include <stddef.h> /*size_t*/

typedef struct PQ_Heap pq_heap_t;

/* Returns: negative value if data1 < data2, 
			positive value if data1 > data2,
			0 if data1 == data2*/
typedef int (*pq_heap_compare_func_t) (const void* data1, const void* data2);

/* Returns:  1 if True , 0 if False  */
typedef int (*pq_heap_is_match_func_t) (const void* data, void* param);


pq_heap_t* PQ_HeapCreate(pq_heap_compare_func_t compare_func);


void PQ_HeapDestroy(pq_heap_t* pqueue);


int PQ_HeapEnqueue(pq_heap_t* pqueue, const void* data);


void* PQ_HeapDequeue(pq_heap_t* pqueue);


void* PQ_HeapPeek(const pq_heap_t* pqueue);


int PQ_HeapIsEmpty(const pq_heap_t* pqueue);


size_t PQ_HeapSize(const pq_heap_t* pqueue);


void PQ_HeapClear(pq_heap_t* pqueue);


void* PQ_HeapErase(pq_heap_t* pqueue, pq_heap_is_match_func_t match_func, void* param);


#endif /* __HEAP_PQ_H__ */
