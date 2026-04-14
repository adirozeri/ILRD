#include <stdio.h>
#include <math.h>
#include <time.h>

#include "AVL.h"
#include "AVL.h"

#define TOTAL_SIZE (size_t)10
#define TREE_HEIGHTS 500
#define log2(x) (log(x))/(log(2))


#define TEST_START(test_name) \
printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
"\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))

static int IntCompare(const void* a, const void* b);
static void TestStressInsert(void);
static void TestStressRemove(void);

double height_lut[TREE_HEIGHTS][2];
int elements[TREE_HEIGHTS];

static void InitializeLut(void)
{
	size_t i=0;
	for (i=1; i<TREE_HEIGHTS; i++)
	{
		height_lut[i][0]= floor(1.44 * log2(i+2) + 0.328);
		height_lut[i][1] = ceil(log2(i+1));
	}

	for (i=1; i<TREE_HEIGHTS; i++)
	{
		elements[i] = i;
	}
}


typedef  struct element
{
	int id;
	char* name;
} element_t;


static int Count(void* data, void* param)
{
    (void)data;
    *(int*)param += 1;
    return 0;
}

static int Sum(void* data, void* param)
{
    *(int*)param += *(int*)data;
    return 0;
}

static int FailOnFifth(void* data, void* param)
{
    (void)data;
    *(int*)param += 1;
    if (*(int*)param == 5)
    {
        return 1;
    }
    return 0;
}

static void TestInsertBig(void)
{
	avl_t* tree = AVLCreate(IntCompare);

	size_t i = 0;
	size_t failed_count = 0;
    TEST_START(TestInsertBig);

	for (i = 1; i < TREE_HEIGHTS; i++)
	{
		AVLInsert(tree, &elements[i]);
		if (height_lut[i][0] < AVLHeight(tree) || AVLHeight(tree) < height_lut[i][1])
		{
			printf("wrong tree height on insertion\n");
			++failed_count;
		}
		if(AVLSize(tree) != i)
		{
			printf("wrong tree size on insertion\n");
			++failed_count;

		}
		
	}

	for (i = 1; i < TREE_HEIGHTS; i++)
	{
		AVLRemove(tree, &elements[i]);
		if (height_lut[TREE_HEIGHTS-1-i][0] < AVLHeight(tree) || AVLHeight(tree) < height_lut[TREE_HEIGHTS-1-i][1])
		{
			printf("wrong tree height on removal\n");
			++failed_count;
		}
		if(AVLSize(tree) != TREE_HEIGHTS-1-i)
		{
			printf("wrong tree size on removal\n");
			++failed_count;

		}
	}
	AVLDestroy(tree);
	

	TEST_RESULT(TestInsertBig, failed_count);
}

static void TestStressInsert(void)
{
	avl_t* tree = AVLCreate(IntCompare);
	avl_t* bst_tree = AVLCreate(IntCompare);

	size_t i = 0;
	size_t failed_count = 0;
	clock_t start_t = 0;
	clock_t end_t = 0;
	double total_t_avl = 0;
	double total_t_bst = 0;
	
    TEST_START(TestStressInsert);


	start_t = clock();
	printf("Starting of the program, start_t = %ld\n", start_t);

	
	for (i = 1; i < TREE_HEIGHTS; i++)
	{
		AVLInsert(tree, &elements[TREE_HEIGHTS-i]);
	}
	printf("size is %ld\n",AVLSize(tree));
	end_t = clock();
	total_t_avl = (double)(end_t - start_t) / CLOCKS_PER_SEC;
	
	
	
	
	printf("Total time taken by CPU: %f\n\n", total_t_avl  );
	start_t = clock();
	printf("Starting of the program, start_t = %ld\n", start_t);

	
	for (i = 1; i < TREE_HEIGHTS; i++)
	{
		BSTInsertRec(bst_tree, &elements[TREE_HEIGHTS-i]);		
	}
	printf("size is %ld\n",AVLSize(bst_tree));
	end_t = clock();
	total_t_bst = (double)(end_t - start_t) / CLOCKS_PER_SEC;

	printf("Total time taken by CPU: %f\n\n", total_t_bst  );

	printf("times %f\n", total_t_bst/total_t_avl);
	TEST_RESULT(TestStressInsert, failed_count);
	AVLDestroy(tree);
	AVLDestroy(bst_tree);

}

static void TestStressRemove(void)
{
	avl_t* tree = AVLCreate(IntCompare);
	avl_t* bst_tree = AVLCreate(IntCompare);

	size_t i = 0;
	size_t failed_count = 0;
	clock_t start_t = 0;
	clock_t end_t = 0;
	double total_t_avl = 0;
	double total_t_bst = 0;
	
    TEST_START(TestStressRemove);
	
	for (i = 1; i < TREE_HEIGHTS; i++)
	{
		AVLInsert(tree, &elements[TREE_HEIGHTS-i]);
	}
	printf("size of avl is %ld\n",AVLSize(tree));
	start_t = clock();
	printf("Starting of the program, start_t = %ld\n", start_t);
	for (i = 1; i < TREE_HEIGHTS; i++)
	{
		AVLRemove(tree, &elements[TREE_HEIGHTS-i]);
	}

	end_t = clock();
	total_t_avl = (double)(end_t - start_t) ;
	printf("Total time taken by CPU: %f\n", total_t_avl  );
	printf("size is %ld\n",AVLSize(tree));


	for (i = 1; i < TREE_HEIGHTS; i++)
	{
		BSTInsertRec(bst_tree, &elements[TREE_HEIGHTS-i]);		
	}
	printf("size of bst is %ld\n",AVLSize(bst_tree));

	start_t = clock();
	printf("Starting of the program, start_t = %ld\n", start_t);
	for (i = 1; i < TREE_HEIGHTS; i++)
	{
		BSTRemoveRec(bst_tree, &elements[TREE_HEIGHTS-i]);		
	}
	end_t = clock();
	total_t_bst = (double)(end_t - start_t) ;
	printf("Total time taken by CPU: %f\n", total_t_bst  );
	printf("size is %ld\n",AVLSize(bst_tree));

	printf("bst/avl times %f\n", total_t_bst/total_t_avl);
	
	TEST_RESULT(TestStressRemove, failed_count);
	AVLDestroy(tree);
	AVLDestroy(bst_tree);

}

static void TestAVLFind(void)
{
    avl_t* tree = AVLCreate(IntCompare);
    size_t i = 0;
    size_t failed_count = 0;
    int* found_data = NULL;
    int not_in_tree = 9999;
    
    TEST_START(TestAVLFind);
    
    /* test find on empty tree */
    found_data = (int*)AVLFind(tree, &elements[1]);
    if (NULL != found_data)
    {
        ++failed_count;
    }
    
    /* insert elements and test find */
    for (i = 1; i < 100; ++i)
    {
        AVLInsert(tree, &elements[i]);
    }
    
    /* test finding existing elements */
    for (i = 1; i < 100; ++i)
    {
        found_data = (int*)AVLFind(tree, &elements[i]);
        if (NULL == found_data || *found_data != elements[i])
        {
            ++failed_count;
        }
    }
    
    /* test finding non-existing element */
    found_data = (int*)AVLFind(tree, &not_in_tree);
    if (NULL != found_data)
    {
        ++failed_count;
    }
    
    AVLDestroy(tree);
    TEST_RESULT(TestAVLFind, failed_count);
}

static void TestAVLForEach(void)
{
    avl_t* tree = AVLCreate(IntCompare);
    size_t i = 0;
    size_t failed_count = 0;
    int count = 0;
    int sum = 0;
    int expected_sum = 0;
    int result = 0;
    
    TEST_START(TestAVLForEach);
    
    /* insert elements */
    for (i = 1; i <= 50; ++i)
    {
        AVLInsert(tree, &elements[i]);
        expected_sum += elements[i];
    }
    
    /* test IN_ORDER traversal with count */
    count = 0;
    result = AVLForEach(tree, Count, IN_ORDER, &count);
    if (0 != result || count != 50)
    {
        ++failed_count;
    }
    
    /* test PRE_ORDER traversal with sum */
    sum = 0;
    result = AVLForEach(tree, Sum, PRE_ORDER, &sum);
    if (0 != result || sum != expected_sum)
    {
        ++failed_count;
    }
    
    /* test POST_ORDER traversal with sum */
    sum = 0;
    result = AVLForEach(tree, Sum, POST_ORDER, &sum);
    if (0 != result || sum != expected_sum)
    {
        ++failed_count;
    }
    
    /* tset callback that fails */
    count = 0;
    result = AVLForEach(tree, FailOnFifth, IN_ORDER, &count);
    if (1 != result)
    {
        ++failed_count;
    }
    
    AVLDestroy(tree);
    TEST_RESULT(TestAVLForEach, failed_count);
}



static void TestAVLInsert(void)
{
    avl_t* tree = AVLCreate(IntCompare);
    size_t i = 0;
    size_t failed_count = 0;
    int result = 0;
    int duplicate = elements[40];
    
    TEST_START(TestAVLInsert);
    
    /* test initial state */
    if (0 == AVLIsEmpty(tree))
    {
        ++failed_count;
    }
    
    /* test inserting elements */
    for (i = 1; i <= 100; ++i)
    {
        result = AVLInsert(tree, &elements[i]);
        if (0 != result)
        {
            ++failed_count;
        }
        
        if (i != AVLSize(tree))
        {
            ++failed_count;
        }
        
        if (0 != AVLIsEmpty(tree))
        {
            ++failed_count;
        }
    }
    
    /* test duplicate insertion 
    result = AVLInsert(tree, &duplicate);
    if (0 != result)
    {
        ++failed_count;
    }
    
    result = AVLInsert(tree, &duplicate);
    if (1 != result)
    {
        ++failed_count;
    }
	*/
    
    /* size hasn't changed after failed duplicate */
    if (100 != AVLSize(tree))
    {
        ++failed_count;
    }
    
    AVLDestroy(tree);
    TEST_RESULT(TestAVLInsert, failed_count);
}

static void TestAVLRemove(void)
{
    avl_t* tree = AVLCreate(IntCompare);
    size_t i = 0;
    size_t failed_count = 0;
    void* removed_data = NULL;
    int not_in_tree = 9999;
    size_t initial_size = 80;
    
    TEST_START(TestAVLRemove);
    
    /* insert elements */
    for (i = 1; i <= initial_size; ++i)
    {
        AVLInsert(tree, &elements[i]);
    }
    
    /* test removing existing elements */
    for (i = 1; i <= initial_size; ++i)
    {
        removed_data = AVLRemove(tree, &elements[i]);
        if (NULL == removed_data || *(int*)removed_data != elements[i])
        {
            ++failed_count;
        }
        
        if (AVLSize(tree) != initial_size - i)
        {
            ++failed_count;
        }
    }
    
    /* test removing non-existing element */
    removed_data = AVLRemove(tree, &not_in_tree);
    if (NULL != removed_data)
    {
        ++failed_count;
    }
    
    /* tree is empty */
    if (0 != AVLSize(tree) || 0 == AVLIsEmpty(tree))
    {
        ++failed_count;
    }
    
    AVLDestroy(tree);
    TEST_RESULT(TestAVLRemove, failed_count);
}
int main()
{

	InitializeLut();
	/* 
	*/
	TestStressInsert();
	TestStressRemove();
	TestInsertBig();
	TestAVLFind();
	TestAVLForEach();
TestAVLRemove();
TestAVLInsert();
	return 0;
}

static int IntCompare(const void* a, const void* b)
{
	return *(int*)a - *(int*)b;
}
