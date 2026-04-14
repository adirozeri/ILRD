#include <string.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

#include "Trie.h"

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))

/* typedef unsigned char uchar_t; */

int main()
{
    trie_t* trie;
    int out_ip = 0;
    trie = TrieCreate(3);
    printf("Print before insert\n============\n");
    PrintTrie(trie);
    printf("============\n");

    TrieInsert(trie, 0, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieInsert(trie, 1, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieInsert(trie, 1, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieInsert(trie, 2, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieInsert(trie, 3, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieInsert(trie, 2, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieInsert(trie, 5, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieInsert(trie, 7, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieInsert(trie, 7, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieInsert(trie, 7, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieInsert(trie, 11, &out_ip);
    printf("trie count = %ld\n", TrieCount(trie));
    /* 


    printf("\n\nNEXT\n");
    TrieInsert(trie, 4); */


    printf("\n\nPRINT AFTER INSERT\n============\n");
    PrintTrie(trie);
    printf("============\n");
    
    TrieRemove(trie, 0);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieRemove(trie, 1);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieRemove(trie, 4);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieRemove(trie, 3);
    printf("trie count = %ld\n", TrieCount(trie));

    TrieRemove(trie, 3);
    printf("trie count = %ld\n", TrieCount(trie));




    

    printf("PRINT AFTER INSERT\n============\n");
    PrintTrie(trie);
    printf("============\n");

    /* 

    
    */
   TrieDestroy(trie);
    

    return 0;
}