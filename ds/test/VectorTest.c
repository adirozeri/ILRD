#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */

#include "Vector.h"

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"

vector_t* TestPushInts()
{
    size_t element_size = sizeof(int);
    size_t initial_capacity = 100;
    size_t i = 0;
    int element = 0;
    size_t failed_tests = 0;
    vector_t* vector = VectorCreate(element_size, initial_capacity);
    
    if (NULL == vector)
    {
        printf(RED "VectorCreate failed in TestPushInts\n" RESET);
        return NULL;
    }
    
    printf(MAGENTA "Started VectorPushBack \n" RESET);
    
    for (i = 0; i < initial_capacity * 3; ++i)
    {
		
        element = i;
        VectorPushBack(vector, &element);
        
        if ((int)i != *(int*)VectorGetAccess(vector, VectorSize(vector)-1))
        {
            ++failed_tests;
        }
    }
	printf(failed_tests ? RED   "Num of VectorPushBack cases failed: %ld\n" RESET : 
                          GREEN "All VectorPushBack Tests Passed!\n"        RESET, failed_tests);
	
	
	
	printf(MAGENTA "Started VectorSafePopBack \n" RESET);
	i = 0;
	while (1<VectorSize(vector))
    {
		
        /* printf("%ld vector size is %ld\n", i, VectorSize(vector)); */
        
        if ((int)(3*initial_capacity-1- i) != *(int*)VectorGetAccess(vector, VectorSize(vector)-1))
        {
			/* printf("%ld vector size is %ld\n",i, VectorSize(vector)); */
			printf("element is %d and element from vector is %d\n",\
							(int)(3*initial_capacity-1- i), *(int*)VectorGetAccess(vector, VectorSize(vector)-1));
            ++failed_tests;
        }
        VectorSafePopBack(vector);
		++i;
		/* printf("-------------------\n"); */
    }
    
    printf(failed_tests ? RED   "Num of VectorSafePopBack cases failed: %ld\n" RESET : 
                          GREEN "All VectorSafePopBack Tests Passed!\n"        RESET, failed_tests);
						  
						  
						  
	printf(MAGENTA "Started VectorPopBack \n" RESET);
	i = 0;
	while (1<VectorSize(vector))
    {
		
        /* printf("%ld vector size is %ld\n", i, VectorSize(vector)); */
        
        if ((int)(3*initial_capacity-1- i) != *(int*)VectorGetAccess(vector, VectorSize(vector)-1))
        {
			/* printf("%ld vector size is %ld\n",i, VectorSize(vector)); */
			printf("element is %d and element from vector is %d\n",\
							(int)(3*initial_capacity-1- i), *(int*)VectorGetAccess(vector, VectorSize(vector)-1));
            ++failed_tests;
        }
        VectorPopBack(vector);
		++i;
		/* printf("-------------------\n"); */
    }
    
    printf(failed_tests ? RED   "Num of VectorPopBack cases failed: %ld\n" RESET : 
                          GREEN "All VectorPopBack Tests Passed!\n"        RESET, failed_tests);
    VectorDestroy(vector);
    return vector;
}

int main()
{
	 TestPushInts(); 
    
	return 0;
}