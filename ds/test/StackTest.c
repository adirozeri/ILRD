#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */

#include "Stack.h"

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"

static const char* lut = "0123456789abcdefghijklmnopqrstuvwxyz";

static void CreateString(char* str, size_t element_size, char c)
{
    size_t i = 0;
    
    for (i = 0; i < element_size; ++i)
    {
        str[i] = c;
    }
    str[element_size] = '\0';
}
static void CreateReturnedString(char* start_adress, size_t element_size, char* out_str)
{
    size_t i = 0;
    
    for (i = 0; i < element_size; ++i)
    {
        out_str[i] = start_adress[i];
    }
    out_str[element_size] = '\0';
}

void TestPushString(size_t stack_size, size_t element_size)
{
    char str[99] = {0};  
    size_t k = 0;
    size_t failed_tests = 0;
	char our_str[99] = {0};
    stack_t* stack = StackCreate(stack_size, element_size);  
    
    printf(MAGENTA "Started TestPushString \n" RESET);
    
    for (k = 0; k < stack_size; ++k)
    {
        CreateString(str, element_size, lut[k]);
        StackPushElement(str, stack);
    }
    printf("\n");
	
	
	
	
    for (k = stack_size; k > 0; --k)  
    {   
        CreateString(str, element_size, lut[k - 1]);  
        CreateReturnedString((char*)StackPeek(stack), element_size, our_str);
        if (0 != strcmp(str, our_str))
        {
            ++failed_tests;
			
            printf("Expected: |%s|\n", str);
			
            printf("Peeked: |%s|\n", our_str);
        }
        StackPopElement(stack);
		
    }
    
    printf(failed_tests ? RED "Num of TestPushString cases failed: %lu\n" RESET : 
                          GREEN "All TestPushString Tests Passed!\n" RESET, 
           (unsigned long)failed_tests);
    
    StackDestroy(stack);

	stack = NULL;
}

stack_t* TestPushDouble()
{
	size_t stack_size = 5;
	double element = 0;
	size_t failed_tests = 0;
	stack_t* stack = StackCreate(stack_size, sizeof(double));
	
	printf(MAGENTA "Started TestPushInts \n" RESET);
	for (element = 0; element < stack_size; ++element)
	{
		printf("%f\n", element);
		StackPushElement((double*)&element, stack);
		if (*(double*)StackPeek(stack) != element)
		{
			++failed_tests;
		}
	}
	printf(failed_tests ? RED "Num of TestPushInts cases failed: %ld\n" RESET : 
								GREEN "All TestPushInts Tests Passed!\n" RESET, failed_tests );
	return stack;
	 
}

stack_t* TestPushInts()
{
	size_t stack_size = 5;
	size_t i = 0;
	int element = -999;
	size_t failed_tests = 0;
	stack_t* stack = StackCreate(stack_size, 4);
	
	printf(MAGENTA "Started TestPushInts \n" RESET);
	for (i = 0; i < stack_size; ++i)
	{
		element = (int)i;
		StackPushElement(&element, stack);
		if (*(int*)StackPeek(stack) != element)
		{
			++failed_tests;
		}
	}
	printf(failed_tests ? RED "Num of TestPushInts cases failed: %ld\n" RESET : 
								GREEN "All TestPushInts Tests Passed!\n" RESET, failed_tests );
	return stack;
	 
}
stack_t* TestPop()
{
	size_t i = 0;
	
	stack_t* stack = TestPushInts();
	size_t stack_size = StackCount(stack);
	size_t failed_tests = 0;
	
	printf(MAGENTA "Started TestPop \n" RESET);
	for (i = 0; i < stack_size; ++i)
	{
		StackPopElement(stack);
		/* printf("%ld\n", StackCount(stack));
		printf("%ld\n\n", stack_size-i-1); */
		if (StackCount(stack) != stack_size-i-1)
		{
			++failed_tests;
		}
		
	}
	printf(failed_tests ? RED "Num of TestPop cases failed: %ld\n" RESET : 
								GREEN "All TestPop Tests Passed!\n" RESET, failed_tests );
	return stack;
}
/* 
stack_t* TestPeek()
{
	size_t i = 0;
	
	stack_t* stack = TestPushInts();
	size_t stack_size = StackCount(stack);
	size_t failed_tests = 0;
	
	printf(MAGENTA "Started TestPeek \n" RESET);
	for (i = 0; i < stack_size; ++i)
	{
		StackPopElement(stack);
		printf("stack count: %ld\n", StackCount(stack));
	}
	printf(failed_tests ? RED "Num of TestPeek cases failed: %ld\n" RESET : 
								GREEN "All TestPeek Tests Passed!\n" RESET, failed_tests );
	return stack;
} */
int main()
{
	size_t i=0;
	for (i=0; i<9; ++i)
	{
		TestPushString(i,  i);		
	}
	
	


	
	return 1;
}