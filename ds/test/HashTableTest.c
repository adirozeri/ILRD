#include <string.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

#include "HashTable.h"
#include "DLL.h"
#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))

static size_t HashFunc(const void* key);
static int IsMatch(const void* data, const void* key, void* param);
static int CountCallback(void* data, void* param);
static int AddOneCallback(void* data, void* param);

static size_t HashDict(const void* key);
static int IsMatchDict(const void* data, const void* key, void* param);
static char** LoadLnxDic(void);
static void InitializeDictHas(char** words);
static void FreeDict(char** words);
void TestLoadFacotAndSD();
static size_t HashFuncForLFAndSD(const void* key);

void TestCreateDestroy()
{
    hash_table_t* ht = NULL;
    size_t fail = 0;
    
    TEST_START(TestCreateDestroy);
    
    ht = HashTableCreate(10, HashFunc, IsMatch);
    if (NULL == ht)
    {
        printf("create fail\n");
        fail = 1;
    }
    
    HashTableDestroy(ht);
    
    TEST_RESULT(TestCreateDestroy, fail);
}

void TestInsertSize()
{
    hash_table_t* ht = NULL;
    int arr[5] = {1, 2, 3, 4, 5};
    size_t i = 0;
    size_t fail = 0;
    
    TEST_START(TestInsertSize);
    
    ht = HashTableCreate(3, HashFunc, IsMatch);
    
    for (i = 0; i < 5; i++)
    {
        if (0 != HashTableInsert(ht, &arr[i], &arr[i]))
        {
            printf("insert fail %ld\n", i);
            fail = 1;
        }
    }
    
    if (5 != HashTableSize(ht))
    {
        printf("size wrong, got %ld\n", HashTableSize(ht));
        fail = 1;
    }
    
    HashTableDestroy(ht);
    
    TEST_RESULT(TestInsertSize, fail);
}

void TestIsEmpty()
{
    hash_table_t* ht = NULL;
    int a = 42;
    size_t fail = 0;
    
    TEST_START(TestIsEmpty);
    
    ht = HashTableCreate(5, HashFunc, IsMatch);
    
    if (!HashTableIsEmpty(ht))
    {
        printf("empty check fail\n");
        fail = 1;
    }
    
    HashTableInsert(ht, &a, &a);
    
    if (HashTableIsEmpty(ht))
    {
        printf("not empty check fail\n");
        fail = 1;
    }
    
    HashTableDestroy(ht);
    
    TEST_RESULT(TestIsEmpty, fail);
}

void TestFindRemove()
{
    hash_table_t* ht = NULL;
    int arr[6] = {10, 20, 30, 40, 50, 60};
    int* res = NULL;
    int key1 = 30;
    int key2 = 99;
    size_t i = 0;
    size_t fail = 0;
    
    TEST_START(TestFindRemove);
    
    ht = HashTableCreate(4, HashFunc, IsMatch);
    for (i = 0; i < 6; i++)
    {
        HashTableInsert(ht, &arr[i], &arr[i]);
    }
    
    
    res = (int*)HashTableFind(ht, &key1, NULL);
    if (NULL == res || *res != 30)
    {
        printf("find fail, expected 30 recieved: %ld\n", *res);
        fail = 1;
    }
    
    
    res = (int*)HashTableFind(ht, &key2, NULL);
    if (NULL != res)
    {
        printf("find nonexist fail\n");
        fail = 1;
    }

    res = (int*)HashTableRemove(ht, &key2, NULL);
    if (NULL != res)
    {
        printf("remove nonexist should return null\n");
        fail = 1;
    }
    
    res = (int*)HashTableRemove(ht, &key1, NULL);
    if (NULL == res || *res != 30)
    {
        printf("remove fail\n");
        fail = 1;
    }
    
    res = (int*)HashTableFind(ht, &key1, NULL);
    if (NULL != res)
    {
        printf("did not actually removed fail\n");
        fail = 1;
    }

    if (5 != HashTableSize(ht))
    {
        printf("size after remove wrong\n");
        fail = 1;
    }
    
    res = (int*)HashTableFind(ht, &key1, NULL);
    if (NULL != res)
    {
        printf("find removed fail\n");
        fail = 1;
    }
    HashTableDestroy(ht);
    
    TEST_RESULT(TestFindRemove, fail);
}

void TestLoadFacotAndSD()
{
    int values[1000] = {0};
    size_t i = 0;
    hash_table_t* ht = NULL;

    for(i = 0; i < 1000; i++)
    {
        values[i] = 1000;
    }

    TEST_START(TestLoadFacotAndSD);

    ht = HashTableCreate(10, HashFuncForLFAndSD, IsMatch);
    for (i = 0; i < 1000; i++)
    {
        values[i] = i;
        if (0 != HashTableInsert(ht, &values[i], &values[i]))
        {
            printf("insert fail %ld\n", i);
        }
    }

    printf("HashTableLoad is: %f\n", HashTableLoad(ht));
    printf("HashTableSD is: %f\n", HashTableSD(ht));

    HashTableDestroy(ht);
    
}

void TestForEach()
{
    hash_table_t* ht = NULL;
    int arr[7] = {1, 2, 3, 4, 5, 6, 7};
    int cnt = 0;
    size_t i = 0;
    size_t fail = 0;
    
    TEST_START(TestForEach);
    
    ht = HashTableCreate(3, HashFunc, IsMatch);
    
    if (0 != HashTableForEach(ht, CountCallback, &cnt))
    {
        printf("empty foreach fail\n");
        fail = 1;
    }
    
    if (0 != cnt)
    {
        printf("empty count wrong\n");
        fail = 1;
    }

    for (i = 0; i < 7; i++)
    {
        HashTableInsert(ht, &arr[i], &arr[i]);
    }
    
    if (0 != HashTableForEach(ht, CountCallback, &cnt))
    {
        printf("foreach fail\n");
        fail = 1;
    }
    
    if (7 != cnt)
    {
        printf("count wrong, got %d expected 7\n", cnt);
        fail = 1;
    }
    
    HashTableDestroy(ht);
    
    TEST_RESULT(TestForEach, fail);
}

int main()
{
    char** words = NULL;
    /* 
    */
    
    TestCreateDestroy();
    TestInsertSize();
    TestIsEmpty();
    TestForEach();

    TestFindRemove();

    words = LoadLnxDic();    InitializeDictHas(words);
    TestLoadFacotAndSD();
    /* 
     */
    

    
    return 0;
}

static size_t HashFunc(const void* key)
{
    return *(int*)key % 10;
}

static int IsMatch(const void* data, const void* key, void* param)
{
    (void)param;
    return *(int*)data == *(int*)key ? 1 : 0; 
}


static int CountCallback(void* data, void* param)
{
    (void)data;
    ++(*(int*)param);
    return 0;
}

static char** LoadLnxDic(void)
{
    char** words = NULL;
    char curr_line[30];
    size_t i = 0;
    size_t total_lines = 104334;
    size_t len = 0;
    FILE *fp = fopen("/usr/share/dict/words", "r");
    
    if (fp == NULL) 
    {
        perror("fopen failed");
    }
    
    words = malloc(total_lines * sizeof(char*));
    
    for (i = 0; i < total_lines; i++)
    {
        if (NULL == fgets(curr_line, sizeof(curr_line), fp)) 
        {
            break;
        }
        
        len = strlen(curr_line);
        curr_line[len - 1] = '\0';
        
        words[i] = (char*)malloc(len + 1);
        if (NULL == words[i])
        {
            while (i > 0)
            {
                free(words[--i]);
            }
            free(words);
            break;
        }
        strcpy(words[i], curr_line);
    }
 
    if (fclose(fp) != 0) 
    {
        perror("fclose failed");
    }

    return words;

}

static void InitializeDictHas(char** words)
{
    size_t i = 0;
    size_t total_lines = 104334;
    hash_table_t* ht = NULL;
    size_t capacity = 26;
    char word[30];
    char* res = NULL;



    char* existing_words[] = 
    {
    "a",
    "aardvark",
    "aardvark's",
    "aardvarks",
    "abaci",
    "aback",
    "abacus",
    "abacuses",
    "abacus's",
    "abaft",
    "abalone",
    "abalone's",
    "abalones",
    "abandon",
    "jessamines",
    "jest",
    "jested",
    "jester",
    "jester's",
    "jesters",
    "jesting",
    "jest's",
    "jests",
    "jet",
    "jet's",
    "jets",
    };

    char* non_existing_words[] =
    {

    "esdasd",
    "iasfasfng",
    "befasfd",
    "bfasfer",
    "berfasf's",
    "befasfrs",
    "bifasfng",
    "lesfasfs",
    "lesfasfsne",
    "dfasfges",
    "dgfasfing",
    "gefasf",
    "gfasfed",
    "gefasfs",
    "tzfasf",
    "tzefasfs",
    "tzifasfer",
    "tzifasfest",
    "tfasfz's",
    };


    ht = HashTableCreate(capacity, HashDict, IsMatchDict);
    for (i = 0; i < total_lines; i++)
    {
        if (0 != HashTableInsert(ht, words[i], words[i]))
        {
            printf("Inset failed\n");
            HashTableDestroy(ht);
            return;
        }
    }

    printf("size is %ld\n", HashTableSize(ht));

    printf("EXISTING CHECK\n");
    for (i = 0; i < 26; i++)
    {
        res = (char*)HashTableFind(ht, existing_words[i], NULL);
        if (NULL == res)
        {
            printf("\n%s is not spelled correctly which is \tBAD\n", existing_words[i]);
        }
        else
        {
            printf("%s is spelled correcly which is \tGOOD\n", existing_words[i]);
        }
    }
    printf("NON EXISTING CHECK\n");
    for (i = 0; i < 19; i++)
    {
        res = (char*)HashTableFind(ht, non_existing_words[i], NULL);
        if (NULL == res)
        {
            printf("%s is not spelled correctly which is \tGOOD\n", non_existing_words[i]);
        }
        else
        {
            printf("%s is spelled correcly which is \tBAD\n", non_existing_words[i]);
        }
    }


    while (1)
    {
        printf("Enter a word(q to exit): ");
        scanf("%s", word);
        if (*word == 'q')
        {
            break;
        }
        res = (char*)HashTableFind(ht, word, NULL);
        if (NULL == res)
        {
            printf("\n%s is not spelled correctly\n", word);
        }
        else
        {
            printf("%s is spelled correcly\n", word);
        }

    }
    HashTableDestroy(ht);
    FreeDict(words);
    

}

static void FreeDict(char** words)
{
    size_t i = 0;
    while (i < 104334)
    {
        free(words[i]);
        i++;
    }

    free(words);
}

static size_t HashDict(const void* key)
{
    return *(unsigned char*)key;
}

static int IsMatchDict(const void* data, const void* key, void* param)
{
    (void)param;
    return (0 == strcmp((char*)data, (char*)key)) ? 1 : 0; 
    
}

static size_t HashFuncForLFAndSD(const void* key)
{
    return *(int*)key%7;
}