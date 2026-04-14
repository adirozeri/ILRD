#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */
#include <stdlib.h>
#include "FSA.h"


#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define MAGENTA "\033[48;5;13m"
#define RESET "\033[0m"

#define END_ALLOC 0xDEADBEAF
#define WORDSIZE (sizeof(size_t))
#define GETALIGNEDBLOCSIZE(bsize) (((bsize) + ((WORDSIZE) - ((bsize) % (WORDSIZE))) % (WORDSIZE)))
#define WORDSINBLOCK(bsize) (GETALIGNEDBLOCSIZE(bsize) / (WORDSIZE))

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))
							
static void PrintList(FSA_t fsa)
{
	size_t* runner = fsa;
	size_t i = 0;

	while (runner != (size_t*)END_ALLOC && i < 20)
	{
		printf("runner is at %ld and pointing to %ld - dif is %ld\n", (size_t)runner, *(size_t*)runner, *(size_t*)runner - (size_t)runner);
		runner = (size_t*)(*(size_t*)runner); 
		++i;
	}
	printf("total free available: %ld", FSACountFreeBlocks(fsa));
	printf("+++++++++++++++\n");
}
int main()
{
	size_t block_size = 17;
	size_t block_num = 3;
	
	size_t *runner1, *runner2, *runner3;
	
	void* mem = malloc(FSASuggestSize(block_size, block_num));

	FSA_t fsa = FSAInit(mem, block_size, block_num);
	PrintList(fsa);
	
	runner1 = FSAAlloc(fsa);
	runner2 = FSAAlloc(fsa);
	runner3 = FSAAlloc(fsa);
	
	
	
	printf("allocated adress %ld\n", (size_t)runner1);
	printf("allocated adress %ld\n", (size_t)runner2);
	printf("allocated adress %ld\n", (size_t)runner3);
	
	
	PrintList(fsa);
	FSAFree(fsa, runner2);
	FSAFree(fsa, runner1);
	FSAFree(fsa, runner3);
	
	PrintList(fsa);
	
	runner1 = FSAAlloc(fsa);
	runner2 = FSAAlloc(fsa);
	runner3 = FSAAlloc(fsa);
	
	printf("allocated adress %ld\n", (size_t)runner1);
	printf("allocated adress %ld\n", (size_t)runner2);
	printf("allocated adress %ld\n", (size_t)runner3);
	
	PrintList(fsa);
	
	FSAFree(fsa, runner2);
	FSAFree(fsa, runner3);
	FSAFree(fsa, runner1);
	
	PrintList(fsa);
	
	free(mem);

	return 1;
}
