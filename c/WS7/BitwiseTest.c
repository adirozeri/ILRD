#include <stdio.h>
#include <math.h>
#include <string.h>


#include "Bitwise.h"

int BinaryToInt(char* bin_str)
{
	int result, pow;
	
	pow = 128;
	result = 0;
	while (*bin_str != '\0')
	{
		if (*bin_str == '1')
		{
			result += pow;
		}
		pow /= 2;
		++bin_str;
	}
	return result;
}

void PrintBinary(int n, char* bin)
{
	int bina[8] = {0};
	int i = 0;
	int j = 0;
	
	if (NULL == bin)
    {
        return;
    }
	
	while (i < 8)
    {
        bina[i] = n % 2;
        n /= 2;
        ++i;
    }
	
	for (j = 7; j >= 0; --j)
    {
        bin[7 - j] = (char)('0' + bina[j]);
    }
    
    bin[8] = '\0';	
	
	
}

	/* test IsPowOfTwoWithoutLoop 
	int i = 0;
	for (i = 0; i < 40; i = i+4)
	{
		printf("%d is multiple of 2? %d\n", i, IsPowOfTwoWithoutLoop(i));
	}
	*/
	
	/* 	test AddOne 
	int i = 0;
	for (i = -10; i < 40; i = i+4)
	{
		printf("%d + 1 = %d\n", i, AddOne(i));
	}
	
	*/
	
	/*ThreeBitsOn
	
	unsigned int arr[20] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20};
	size_t size = 20;
	ThreeBitsOn(arr,  size);
	
	*/
	
	/*	CheckSecondAndSixthBits test
	char ch = 65;
	printf("%c is %d\n", ch, CheckSecondAndSixthBits(ch));
	*/
	
	/* test CheckSecondAndSixthBits CheckSecondOrSixthBits
	size_t i, size;
	int int_byte, and26, or26;
	
	char* test_strings[] = 
	{
		"01101110",
		"01010111",
		"01101100",
		"01010000",
		"01100011" 
	};
	int expected[] = {2,1,1,0,2};
	size = 5;
	for (i = 0; i < size; ++i)
	{
		int_byte = BinaryToInt(test_strings[i]);
		and26 = CheckSecondAndSixthBits(int_byte);
		or26 = CheckSecondOrSixthBits(int_byte);
		if (expected[i] != (and26 + or26))
		{
			printf("wrong value for %d is %c - 2&6 = %d, 2|6 = %d \n", int_byte, int_byte, and26, or26);
		}
	}
	printf("CheckSecondAndSixthBit, CheckSecondOrSixthBitsTest done no errors found\n");
	*/

	/* SwapThirdAndFifthBits
	int i;
	int size = 5;
	char bin[9];
	char* test_strings[] = 
	{
		"01101110",
		"01010111",
		"01101100",
		"01010000",
		"01100011" 
	};
	
	char* expected[] =
	{
		"01111010",
		"01010111",
		"01111000",
		"01000100",
		"01100011" 
	};
	printf("SwapThirdAndFifthBits test starting\n");
	for (i = 0; i < size; ++i)
	{
		PrintBinary(SwapThirdAndFifthBits(BinaryToInt(test_strings[2])), bin);
		if (strcmp(expected[2], bin) != 0)
		{
			printf("failed test before swap = %s, after = %s\n", test_strings[2], bin);
		}
	}
	printf("SwapThirdAndFifthBits test is done with above failed test\n");
	*/
	
	/* SwapBitwise test 
	unsigned char str1[] = "1";
	unsigned char str2[] = "2";
	printf("before swap: str1 = %s, str2 = %s ", str1, str2);
	SwapBitwise(str1, str2);
	printf("after swap: str1 = %s, str2 = %s\n", str1, str2);
	*/

	/* test for CountSetBitsWithLoop
	int ans;
	size_t i;
	
	int test_nums[15] = {3,7,15,31,63,127,255,1,2,4,8,16,78,79,80};
	int expected[15] = {2,3,4,5,6,7,8,1,1,1,1,1,4,5,2};
	
	printf("Test for CountSetBitsWithLoop is starting.\n");
	for (i = 0; i < 15; ++i)
	{
		ans = CountSetBitsWithLoop(test_nums[i]);
		if (ans != expected[i])
		{
			printf("Wrong answer for %d, got %d, expected %d\n", test_nums[i], ans, expected[i]);
		}
		
	}
	printf("Test for CountSetBitsWithLoop endded see failed cases above.\n");
	*/

	/* test for ByteMirrorWithoutLoop
	int mirror;
	size_t i;
	size_t size = 6;
	unsigned char byte[6] = {128,155,53,79,107,81};
	unsigned char expected[6] = {1,217,172,242,214,138};
	
	printf("Test for ByteMirrorWithoutLoop is starting.\n");
	for (i = 0; i < size; ++i)
	{
		mirror = ByteMirrorWithoutLoop(byte[i]);
		if (mirror != expected[i])
		{
			printf("for value %d return value is %d expected %d\n", byte[i], mirror, expected[i]);			
		}
	}
	printf("Test for ByteMirrorWithoutLoop endded see failed cases above.\n");
	*/

	/* test for ByteMirrorWithLoop
	int mirror;
	size_t i;
	size_t size = 6;
	unsigned char byte[6] = {128,155,53,79,107,81};
	unsigned char expected[6] = {1,217,172,242,214,138};
	
	printf("Test for ByteMirrorWithLoop is starting.\n");
	for (i = 0; i < size; ++i)
	{
		mirror = ByteMirrorWithLoop(byte[i]);
		if (mirror != expected[i])
		{
			printf("for value %d return value is %d expected %d\n", byte[i], mirror, expected[i]);			
		}
	}
	printf("Test for ByteMirrorWithLoop endded see failed cases above.\n");
	*/

	/* test for CountSetBitsWithoutLoop
	int set_count;
	size_t i;
	size_t size = 16;
	int test_num[16] = {265,174,68,442,288,100,6,499,65,468,52,186,139,244,474,300};
	int expected[16] = {3,5,2,6,2,3,2,7,2,5,3,5,4,5,6,4};

	printf("Test for CountSetBitsWithoutLoop is starting.\n");
	for (i = 0; i < size; ++i)
	{
		set_count = CountSetBitsWithoutLoop(test_num[i]);
		if (set_count != expected[i])
		{
			printf("for value %d return value is %d expected %d\n", test_num[i], set_count, expected[i]);			
		}
	}
	printf("Test for CountSetBitsWithoutLoop endded see failed cases above.\n");
	*/

int main()

{
	int mirror;
	size_t i;
	size_t size = 6;
	unsigned char byte[6] = {128,155,53,79,107,81};
	unsigned char expected[6] = {1,217,172,242,214,138};
	
	printf("Test for ByteMirrorWithLoop is starting.\n");
	for (i = 0; i < size; ++i)
	{
		mirror = ByteMirrorWithLoop(byte[i]);
		if (mirror != expected[i])
		{
			printf("for value %d return value is %d expected %d\n", byte[i], mirror, expected[i]);			
		}
	}
	printf("Test for ByteMirrorWithLoop endded see failed cases above.\n");

	
	return 0;

}