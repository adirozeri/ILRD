#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */
#include <stdlib.h> /* malloc */
#include "Recursion.h"
#include "Stack.h"

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"

#define HAVE_SAME_SIGN(a, b) \
    (((a) == 0 && (b) == 0) || \
     ((a) > 0 && (b) > 0) || \
     ((a) < 0 && (b) < 0))


#define TOTAL_NODES 20
#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))


int data[] = {20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0};
int data_unsorted[] = {1,0,2,9,3,8,4,7,5,6};

static void TestIterativeFibonacci(void);
static int TestFlip(size_t list_size);
static void TestFlipMany();
static void Destroy(node_t* head, node_t* tail);
static void TestStackSort(void);
static void TestStrCmp(void);
static void TestStrLen(void);
static void TestStrCpy(void);
static void TestRecursiveStrCat(void) ;
static void TestRecursiveFibonacci(void);
static void TestRecursiveStrStr(void);


int main()
{
    size_t i=0;
    size_t j=0;
    char* str = "123456";
    char* strings[14] = {"a","aaa","aad","avav","av","avavavav","va","vav","ds","dds","ddss","ssd","sdd","sd"};

    TestRecursiveFibonacci();
    TestIterativeFibonacci();
    TestFlipMany();

    TestStackSort();
    TestStrCmp();
    TestStrLen();
    TestStrCpy();
    TestRecursiveStrCat();
    TestRecursiveStrStr();
    return 0;
}


static void TestIterativeFibonacci(void)
{
    int fibb_series[20] = {0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144, 233, 377, 610, 987, 1597, 2584, 4181};
    int fib_element = 0;
    size_t failed_count = 0;

    TEST_START(TestIterativeFibonacci);
    for (fib_element = 0; fib_element < 20; fib_element++)
    {
        if (IterativeFibonacci(fib_element) != fibb_series[fib_element])
        {
            printf("wrong calculation of IterativeFibonacci(%d)=%d should be %d\n", fib_element, IterativeFibonacci(fib_element), fibb_series[fib_element]);
            failed_count++;
        }
    }
    TEST_RESULT(TestIterativeFibonacci, failed_count);
}

static void TestStrCmp(void)
{
    size_t i=0;
    size_t j=0;
    size_t failed_count = 0;
    char* strings[14] = {"a","aaa","aad","avav","av","avavavav","va","vav","ds","dds","ddss","ssd","sdd","sd"};

    TEST_START(TestStrCmp);

    for (i=0; i<14; i++)
    {
        for (j=0; j<14; j++)
        {
            if (!HAVE_SAME_SIGN(strcmp(strings[i], strings[j]),RecursiveStrCmp(strings[i], strings[j])))
            {
                ++failed_count;
                printf("str1: %s\t str2: %s\t strcp: %d\t RecursiveStrCmp %d\t\n", strings[i], strings[j], strcmp(strings[i], strings[j]), RecursiveStrCmp(strings[i], strings[j]));
            }
        }
    }
    TEST_RESULT(TestStrCmp, failed_count);

}

static void TestStrLen(void)
{
    size_t i = 0;
    size_t failed_count = 0;

    char* strings[14] = {"a","aaa","aad","avav","av","avavavav","va","vav","ds","dds","ddss","ssd","sdd","sd"};
    TEST_START(TestStrLen);

    for (i=0; i<14; i++)
    {
        failed_count += strlen(strings[i]) != RecursiveStrLen(strings[i]);
    }
    TEST_RESULT(TestStrLen, failed_count);

}

static node_t* CreateList(size_t list_size)
{
	node_t* tmp = NULL;
	size_t i = 0;
	node_t* node = NULL;
		
	for (i=0; i < list_size; ++i)
	{
		node = malloc(sizeof(node_t));
		node->data = data[i % 19];
		node->next = tmp;
		tmp = node;
	}
	return node;
}

static void TestFlipMany()
{
    size_t test_failed = 0;
    printf(MAGENTA "Started Flip \n" RESET);
    test_failed += TestFlip(0);
    test_failed += TestFlip(1);
    test_failed += TestFlip(2);
    test_failed += TestFlip(10);
    printf(test_failed ? RED   "Num of Flip cases failed: %ld\n" RESET : 
                          GREEN "All Flip Tests Passed!\n"        RESET, test_failed);
}

static int TestFlip(size_t list_size)
{
	int is_test_failed = 0;
	size_t i = 0;
	node_t* tmp = NULL;
	node_t* head = CreateList(list_size);
	node_t* flip = NULL;
	flip = RecursiveFlipList(head);
		
	tmp = flip;
	for (i = 20 ; i > 20 - list_size ; --i)
	{	
		if (tmp->data != (int)i)
		{
			is_test_failed = 1;
			break;
		}
		tmp = tmp->next;
	}
	Destroy(flip, NULL); 
	return is_test_failed;
}

static void Destroy(node_t* head, node_t* tail)
{
    node_t* tmp1 = NULL;
    node_t* tmp2 = NULL;
    
    tmp1 = head;
    while (tmp1 != NULL && tmp1 != tail)
    {
        tmp2 = tmp1->next;
        free(tmp1);    
        tmp1 = tmp2;
    }
    
 
    if (tail != NULL)
    {
        free(tail);
    }
}

void TestRecursiveFibonacci(void)
{
    int fibb_series[20] = {0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144, 233, 377, 610, 987, 1597, 2584, 4181};
    int fib_element = 0;
    size_t failed_count = 0;

    TEST_START(TestRecursiveFibonacci);
    for (fib_element = 0; fib_element < 20; fib_element++)
    {
        if (RecursiveFibonacci(fib_element) != fibb_series[fib_element])
        {
            printf("wrong calculation of RecursiveFibonacci(%d)=%d should be %d\n", fib_element, RecursiveFibonacci(fib_element), fibb_series[fib_element]);
            failed_count++;
        }
    }
    TEST_RESULT(TestRecursiveFibonacci, failed_count);
}

static void TestStackSort(void)
{
    stack_t* stack = StackCreate(10, 4);
    size_t failed_count = 0;
    size_t i = 0;
    /************************************************************/
    TEST_START(TestStackSort);
    for(i = 0; i < 10; i++)
    {
        StackPushElement(&data_unsorted[i], stack);
    }

    RecursiveSortStack(stack);

    i = 0;
    while(!StackIsEmpty(stack))
    {
        if (*(int*)StackPeek(stack) != (int)i)
        {
            failed_count = 1;
            return;
        }
        StackPopElement(stack);
        i++;
    }
    TEST_RESULT(TestStackSort, failed_count);
    StackDestroy(stack);
    /************************************************************/

}

static void TestStrCpy(void)
{
	size_t i, tests_size, failed_count;

	char* my_func_return = NULL;
    char* strcmp_return = NULL;
	char* str_recu = NULL;
    char* str_string = NULL;
    
	char* str1_strings[] = {"1234","1234","1234","fewD","|ASDds/asd\\sdf \"","\\g\\g\b\b\b\b","EOARR"};

	failed_count = 0;
	tests_size = 0;
	
	tests_size = 7;
    TEST_START(TestStrCpy);

	for (i = 0; i < tests_size; ++i)
	{
		str_recu = (char *)malloc(strlen(str1_strings[i])+1);
		str_string = (char *)malloc(strlen(str1_strings[i])+1);
		
		my_func_return = RecursiveStrCpy(str_recu, str1_strings[i]);
        strcmp_return = RecursiveStrCpy(str_string, str1_strings[i]);
		if (strcmp(my_func_return, strcmp_return) != 0)
		{
			printf("recursive = |%s|, strcpy = |%s|\n", my_func_return, strcmp_return);
            ++failed_count;
		}

		free(str_recu);
        free(str_string);
        str_recu = NULL;
        str_string = NULL;
        my_func_return = NULL;
        strcmp_return = NULL;
	}
    TEST_RESULT(TestStrCpy, failed_count);

}

static void TestRecursiveStrCat(void) 
{
    size_t failed_count = 0;
    
    char src1[100] = "123a4";
    char dest1[100] = "5678";
    char expected1[100] = "5678";

    char src2[100] = "12345";
    char dest2[100] = "1234";
    char expected2[100] = "1234";
        
    char src3[100] = "12";
    char dest3[100] = "1234";
    char expected3[100] = "1234";
        
    char src4[100] = "12";
    char dest4[100] = "1234";
    char expected4[100] = "1234";
        
    char src5[100] = "1234";
    char dest5[100] = "1234";
    char expected5[100] = "1234";

    TEST_START(TestRecursiveStrCat);
    
    strcat(expected1, src1);
    strcat(expected2, src2);
    strcat(expected3, src3);
    strcat(expected4, src4);
    strcat(expected5, src5);
    
    RecursiveStrCat(dest1, src1);
    RecursiveStrCat(dest2, src2);
    RecursiveStrCat(dest3, src3);
    RecursiveStrCat(dest4, src4);
    RecursiveStrCat(dest5, src5);
    
    if (strcmp(expected1, dest1) != 0){++failed_count;printf("test1: got '%s', expected '%s'\n", dest1, expected1);}
    
    if (strcmp(expected2, dest2) != 0){++failed_count;printf("test2: got '%s', expected '%s'\n", dest2, expected2);}
    
    if (strcmp(expected3, dest3) != 0){++failed_count;printf("test3: got '%s', expected '%s'\n", dest3, expected3);}
    
    if (strcmp(expected4, dest4) != 0){++failed_count;printf("test4: got '%s', expected '%s'\n", dest4, expected4);}
    
    if (strcmp(expected5, dest5) != 0){++failed_count;printf("test5: got '%s', expected '%s'\n", dest5, expected5);}
    
    TEST_RESULT(TestRecursiveStrCat, failed_count);
}

static void TestRecursiveStrStr(void) 
{
    size_t failed_count = 0;
    const char* result = NULL;
    const char* expected = NULL;
    
    const char haystack1[] = "3216 651 ";
    const char needle1[] = "651";
    
    const char haystack2[] = "abcdefgh";
    const char needle2[] = "cde";
    
    const char haystack3[] = "123123";
    const char needle3[] = "123";
    
    const char haystack4[] = "64986";
    const char needle4[] = "xyz";
    
    const char haystack5[] = "31518561";
    const char needle5[] = "185";
    
    const char haystack6[] = "654981";
    const char needle6[] = "";
    
    const char haystack7[] = "test";
    const char needle7[] = "test";
    
    const char haystack8[] = "123";
    const char needle8[] = "654651235489";
    
    const char haystack9[] = "619815";
    const char needle9[] = "9";
    
    const char haystack10[] = "abcdef";
    const char needle10[] = "ef";
    
    const char haystack11[] = "aaab";
    const char needle11[] = "aab";
    
    const char haystack12[] = "";
    const char needle12[] = "";
    
    const char haystack13[] = "";
    const char needle13[] = "x";

    TEST_START(TestRecursiveStrStr);
    
    expected = strstr(haystack1, needle1);
    result = RecursiveStrStr(haystack1, needle1);
    if (result != expected)
    {
        ++failed_count;
        printf("test1: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack2, needle2);
    result = RecursiveStrStr(haystack2, needle2);
    if (result != expected)
    {
        ++failed_count;
        printf("test2: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack3, needle3);
    result = RecursiveStrStr(haystack3, needle3);
    if (result != expected)
    {
        ++failed_count;
        printf("test3: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack4, needle4);
    result = RecursiveStrStr(haystack4, needle4);
    if (result != expected)
    {
        ++failed_count;
        printf("test4: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack5, needle5);
    result = RecursiveStrStr(haystack5, needle5);
    if (result != expected)
    {
        ++failed_count;
        printf("test5: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack6, needle6);
    result = RecursiveStrStr(haystack6, needle6);
    if (result != expected)
    {
        ++failed_count;
        printf("test6: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack7, needle7);
    result = RecursiveStrStr(haystack7, needle7);
    if (result != expected)
    {
        ++failed_count;
        printf("test7: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack8, needle8);
    result = RecursiveStrStr(haystack8, needle8);
    if (result != expected)
    {
        ++failed_count;
        printf("test8: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack9, needle9);
    result = RecursiveStrStr(haystack9, needle9);
    if (result != expected)
    {
        ++failed_count;
        printf("test9: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack10, needle10);
    result = RecursiveStrStr(haystack10, needle10);
    if (result != expected)
    {
        ++failed_count;
        printf("test10: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack11, needle11);
    result = RecursiveStrStr(haystack11, needle11);
    if (result != expected)
    {
        ++failed_count;
        printf("test11: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack12, needle12);
    result = RecursiveStrStr(haystack12, needle12);
    if (result != expected)
    {
        ++failed_count;
        printf("test12: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    expected = strstr(haystack13, needle13);
    result = RecursiveStrStr(haystack13, needle13);
    if (result != expected)
    {
        ++failed_count;
        printf("test13: got %p, expected %p\n", (void*)result, (void*)expected);
    }
    
    TEST_RESULT(TestRecursiveStrStr, failed_count);
}