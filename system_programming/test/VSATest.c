#include <stdio.h>  /* printf() */
#include <stdlib.h> /* malloc() */

#include "VSA.h"
#include "Test.h"

#define WORD sizeof(size_t)
#define ALIGN_UP(n_bytes) (((n_bytes + WORD - 1) / WORD) * WORD)
#define METADATA 16


/*========================== Test funcs Declarations ==========================*/

void TestVSAInit(void);
void TestVSAAlloc(void);
void TestVSAAllocMoreCases(void);


/*============================== -----MAIN----- ==============================*/
int main(void)
{
	TestVSAInit();
	TestVSAAlloc();
	TestVSAAllocMoreCases();
	
	TEST_SUMMARY();
	return 0;
}


/*============================= Static Vars =============================*/
static size_t base = 0;
static size_t size = 800;


/*============================= TestVSAInit =============================*/

void TestVSAInit(void)
{
	void* mem_block = NULL;
	VSA_t* vsa = NULL;
	
	TEST_HEADER("VSAInit");
	
	mem_block = malloc(size);
	if (NULL == mem_block)
	{
		return;
	}
	
	vsa = VSAInit(mem_block, size);
	EXPECT_EQ_PTR(mem_block, vsa);
	
	base = VSALargestBlock(vsa);
	EXPECT_TRUE(0 < base && size > base);
	
	
	free(mem_block);
	
	TEST_PROGRESS();
}


/*============================= TestVSAAlloc =============================*/

void TestVSAAlloc(void)
{
	void* mem_block = NULL;
	VSA_t* vsa = NULL;
	void* check_alloc_ptr = NULL;
	void* check_alloc_ptr2 = NULL;
	void* check_alloc_ptr3 = NULL;
	void* check_alloc_ptr4 = NULL;
	size_t to_alloc = 100;
	size_t to_alloc2 = 400;
	size_t failed_alloc = 496;
	size_t to_alloc3 = 240;
	
	TEST_HEADER("VSAAlloc");
	
	mem_block = malloc(size);
	if (NULL == mem_block)
	{
		return;
	}
	
	vsa = VSAInit(mem_block, size);
	check_alloc_ptr = VSAAlloc(vsa, to_alloc); /*776 - 104(aligned up) - 16 = 656*/
	EXPECT_TRUE(check_alloc_ptr != vsa);
	EXPECT_TRUE(check_alloc_ptr != NULL);
	EXPECT_TRUE(0 == (size_t)check_alloc_ptr % WORD);
	
	check_alloc_ptr2 = VSAAlloc(vsa, to_alloc2); /*656 - 400 - 16 = 240	*/
	EXPECT_TRUE(check_alloc_ptr2 != check_alloc_ptr);
	EXPECT_TRUE(check_alloc_ptr2 != vsa);
	EXPECT_TRUE(check_alloc_ptr2 != NULL);
	EXPECT_TRUE(0 == (size_t)check_alloc_ptr2 % WORD);
	EXPECT_EQ_SZ(VSALargestBlock(vsa), 
				 (base - (ALIGN_UP(to_alloc) + to_alloc2 + 2 * METADATA)));
	
	check_alloc_ptr3 = VSAAlloc(vsa, failed_alloc);
	EXPECT_TRUE(check_alloc_ptr3 == NULL);
	
	check_alloc_ptr3 = VSAAlloc(vsa, to_alloc3);
	EXPECT_TRUE(check_alloc_ptr3 != check_alloc_ptr);
	EXPECT_TRUE(check_alloc_ptr3 != check_alloc_ptr2);
	EXPECT_TRUE(check_alloc_ptr3 != vsa);
	EXPECT_TRUE(check_alloc_ptr3 != NULL);
	EXPECT_TRUE(0 == (size_t)check_alloc_ptr3 % WORD);
	EXPECT_EQ_SZ(VSALargestBlock(vsa), 0);
	
	VSAFree(check_alloc_ptr); 
	EXPECT_EQ_SZ(VSALargestBlock(vsa), ALIGN_UP(to_alloc));
	VSAFree(check_alloc_ptr2);
	EXPECT_EQ_SZ(VSALargestBlock(vsa), ALIGN_UP(to_alloc) + to_alloc2 + METADATA);
	
	VSAAlloc(vsa, failed_alloc);/*now there's enough space to alloc 'failed_alloc'*/
	EXPECT_EQ_SZ(VSALargestBlock(vsa), WORD);
	check_alloc_ptr4 = VSAAlloc(vsa, WORD);
	EXPECT_TRUE(check_alloc_ptr4 != NULL);
	EXPECT_EQ_SZ(VSALargestBlock(vsa), 0);
	
	
	free(mem_block);
	
	TEST_PROGRESS();
}


/*============================= TestVSAAllocMoreCases =============================*/

void TestVSAAllocMoreCases(void)
{
	void* mem_block = NULL;
	VSA_t* vsa = NULL;
	void* check_alloc_ptr = NULL;
	void* check_alloc_ptr2 = NULL;
	void* check_alloc_ptr3 = NULL;
	void* check_alloc_ptr4 = NULL;
	void* check_failed_alloc_ptr = NULL;
	size_t to_alloc = 194;
	size_t to_alloc_whats_left = 112;
	size_t failed_alloc = 250;
	size_t to_alloc_small = 1;
	
	
	TEST_HEADER("MoreCases");
	
	mem_block = malloc(size);
	if (NULL == mem_block)
	{
		return;
	}
	
	vsa = VSAInit(mem_block, size);
	check_alloc_ptr = VSAAlloc(vsa, base);
	EXPECT_EQ_SZ((char*)check_alloc_ptr - (char*)vsa, 16); 
	EXPECT_TRUE(check_alloc_ptr != NULL);
	EXPECT_EQ_SZ(VSALargestBlock(vsa), 0); 
	
	VSAFree(check_alloc_ptr); 
	EXPECT_EQ_SZ(VSALargestBlock(vsa), base);
	
	check_alloc_ptr = VSAAlloc(vsa, to_alloc); /*776 - 200(aligned up) - 16 = 560*/
	EXPECT_TRUE(check_alloc_ptr != vsa);
	EXPECT_TRUE(check_alloc_ptr != NULL);
	EXPECT_EQ_SZ((char*)check_alloc_ptr - (char*)vsa, 16);
	
	check_alloc_ptr2 = VSAAlloc(vsa, to_alloc); /*560 - 200 - 16 = 344*/
	EXPECT_TRUE(check_alloc_ptr2 != vsa);
	EXPECT_TRUE(check_alloc_ptr2 != NULL);
	EXPECT_EQ_SZ((char*)check_alloc_ptr2 - (char*)check_alloc_ptr, ALIGN_UP(to_alloc) + METADATA);
	
	check_alloc_ptr3 = VSAAlloc(vsa, to_alloc); /*344 - 200 - 16 = 128*/
	EXPECT_TRUE(check_alloc_ptr3 != vsa);
	EXPECT_TRUE(check_alloc_ptr3 != NULL);
	EXPECT_EQ_SZ((char*)check_alloc_ptr3 - (char*)check_alloc_ptr2, ALIGN_UP(to_alloc) + METADATA);
	EXPECT_EQ_SZ((char*)check_alloc_ptr3 - (char*)check_alloc_ptr, 
		2*(ALIGN_UP(to_alloc) + METADATA));
	
	check_alloc_ptr4 = VSAAlloc(vsa, to_alloc_whats_left); 
	EXPECT_TRUE(check_alloc_ptr4 != NULL);
	EXPECT_EQ_SZ(VSALargestBlock(vsa), 0); 
		
	VSAFree(check_alloc_ptr);
	VSAFree(check_alloc_ptr3);
	
	check_failed_alloc_ptr = check_alloc_ptr2; /*making sure the failed alloc returns NULL*/ 
	check_failed_alloc_ptr = VSAAlloc(vsa, failed_alloc);
	EXPECT_TRUE(check_failed_alloc_ptr == NULL);
	
	check_alloc_ptr = VSAAlloc(vsa, to_alloc); 
	EXPECT_TRUE(check_alloc_ptr != NULL);
	check_alloc_ptr3 = VSAAlloc(vsa, to_alloc); 
	EXPECT_TRUE(check_alloc_ptr3 != NULL);
	VSAFree(check_alloc_ptr);
	VSAFree(check_alloc_ptr2); /*416 left*/
	check_alloc_ptr = VSAAlloc(vsa, 2 * ALIGN_UP(to_alloc)); 
	EXPECT_TRUE(check_alloc_ptr != NULL);
	EXPECT_EQ_SZ(VSALargestBlock(vsa), 0); 
	
	VSAFree(check_alloc_ptr); VSAFree(check_alloc_ptr3); VSAFree(check_alloc_ptr4);
	EXPECT_EQ_SZ(VSALargestBlock(vsa), base);
	check_alloc_ptr = VSAAlloc(vsa, to_alloc_small);
	
	free(mem_block);
	
	TEST_PROGRESS();
}

