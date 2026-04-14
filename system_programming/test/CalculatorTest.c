#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */
#include <stdlib.h>

#include "Calculator.h"
#include "Stack.h"


#define RESET_BUFFER(buffer) memset((buffer), 0, sizeof((buffer)));
#define INT_READ_FROM_BUFFER(b) *(int*)(&(b))

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))


static size_t TestBasicOperations(void);
static void TestOmerTests(void);
static void TestCalculate(void);

static char* calc_status[4] = {"CALC_SUCCESS","CALC_MATH_ERROR","CALC_SYNTAX_ERROR","CALC_ALLOC_FAILURE"};


int main(void)
{
    TestOmerTests();
    
    return 0;
}

static void TestOmerTests(void)
{
    calc_status_t status = CALC_SUCCESS;
    double result = 0;
	/*
	size_t failed = 0;
    
	char str3[100] = "8+8*3-2^";             		
	char str4[100] = "2/0";                         
	char str6[100] = "3-2)*5";                      
	char str7[100] = "(3-2)*5+ 5*(4+4+4";			
	char str10[100] = "3- 2";			
	char str11[100] = "3 -2";			
	
	char str[100] = "7+8";                          
	char str2[100] = "8+8*3+-2^5";          		
	char str5[100] = "8++8*((3-2)*5)";     			
	char str8[100] = "4-3-2-1\n";                   
	char str9[100] = "4^3^2^1\n";                   
	char str12[100] = "*3"; 
	char str13[100] = "3 - 5"; 
	*/
    TEST_START(BasicOperations);

	status = Calculate("- 5", &result);
	printf("result iswwwW : %f\n",result);
	printf("status iswwwW : %s{%d}\n",calc_status[status],status);



}
