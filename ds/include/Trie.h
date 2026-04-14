#ifndef __TRIE_H__
#define __TRIE_H__

#include <stddef.h> /* size_t */

typedef struct Trie trie_t;

trie_t* TrieCreate(size_t num_bits);

void TrieDestroy(trie_t* trie);

int TrieInsert(trie_t* trie, const unsigned int ip, unsigned int* out_ip);

int TrieRemove(trie_t* trie, const unsigned int ip);


size_t TrieCount(const trie_t* trie);

void PrintTrie(trie_t* trie);


#endif /* __TRIE_H__ */