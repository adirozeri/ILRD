#include "BitArray.h"
#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */

#define GREEN "\033[48;5;2m"
#define RED "\033[48;5;1m"
#define RESET "\033[0m"


void MyTestToString(bit_array_t bitarr)
{
	char str[64];
	size_t i = 0;
	BitArrayToString(bitarr, str);
		while (*(str+i) != '\0')
	{
		if ((i % 8 == 0) && (i != 0))
		{
			printf("|" );
		}
		printf("%c", *(str+i));
		++i;
		
		
	}
	printf("\n");
}

void TestBitArrayModifyBit()
{
	size_t i = 0;
	size_t failed_tests_reset = 0;
	size_t failed_tests_set = 0;
	size_t expected_reset[] ={\
	-2, -3, -5, -9, -17, -33, -65, -129, -257, \
	-513, -1025, -2049, -4097, -8193, -16385, -32769, -65537, \
	-131073, -262145, -524289, -1048577, -2097153, -4194305, -8388609, -16777217, \
	-33554433, -67108865, -134217729, -268435457, -536870913, -1073741825, -2147483649, -4294967297, \
	-8589934593, -17179869185, -34359738369, -68719476737, -137438953473, -274877906945, -549755813889, -1099511627777, \
	-2199023255553, -4398046511105, -8796093022209, -17592186044417, -35184372088833, -70368744177665, -140737488355329, -281474976710657, \
	-562949953421313, -1125899906842625, -2251799813685249, -4503599627370497, -9007199254740993, -18014398509481985, -36028797018963969, -72057594037927937, \
	-144115188075855873, -288230376151711745, -576460752303423489, -1152921504606846977, -2305843009213693953, -4611686018427387905, 9223372036854775807};
	
	size_t expected_set[] ={\
	1, 2, 4, 8, 16, 32, 64, 128, 256, \
	512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, \
	131072, 262144, 524288, 1048576, 2097152, 4194304, 8388608, 16777216, \
	33554432, 67108864, 134217728, 268435456, 536870912, 1073741824, 2147483648, 4294967296, \
	8589934592, 17179869184, 34359738368, 68719476736, 137438953472, 274877906944, 549755813888, 1099511627776, \
	2199023255552, 4398046511104, 8796093022208, 17592186044416, 35184372088832, 70368744177664, 140737488355328, 281474976710656, \
	562949953421312, 1125899906842624, 2251799813685248, 4503599627370496, 9007199254740992, 18014398509481984, 36028797018963968, 72057594037927936, \
	144115188075855872, 288230376151711744, 576460752303423488, 1152921504606846976, 2305843009213693952, 4611686018427387904};
	printf("BitArrayModifyBit_0 and BitArrayResetAll Started\n");	
	
	for (i=0; i < 64; ++i)
	{
		if (BitArrayModifyBit((size_t)0xffffffffffffffff, i, 0) != expected_reset[i])
		{
			++failed_tests_reset;
		}
	}
	printf(failed_tests_reset ? RED "Num of BitArrayModifyBit_0 cases failed: %ld\n" RESET : 
								GREEN "All BitArrayModifyBit_0 Tests Passed!\n" RESET, failed_tests_reset );
	
	printf("BitArrayModifyBit_1 and BitArrayResetAll Started\n");	
	failed_tests_set = 0;
	for (i=0; i < 63; ++i)
	{
		if (BitArrayModifyBit((size_t)0, i, 1) != expected_set[i])
		{
			++failed_tests_set;
		}
	}
	
	printf(failed_tests_set ? RED "Num of BitArrayModifyBit_1 cases failed: %ld\n" RESET : 
								GREEN "All BitArrayModifyBit_1 Tests Passed!\n" RESET, failed_tests_set );
	
}

void TestBitArraySetResetAll()
{
	bit_array_t bitarr = 0;
	size_t set_all_failed_tests = 0;
	size_t rest_all_failed_tests = 0;
	printf("TestBitArraySetAll Started\n");
	for (bitarr = 0; bitarr < 0xfffffffffff; bitarr=bitarr+0xffffff)
	{
		if (BitArraySetAll(bitarr) != 0xffffffffffffffff)
		{
			++set_all_failed_tests;
		}
	}
	printf(set_all_failed_tests ? RED "Num of TestBitArraySetAll cases failed: %ld\n" RESET : GREEN "All TestBitArraySetAll Tests Passed!\n" RESET, set_all_failed_tests );
	
	
	printf("TestBitArrayResetAll Started\n");
	for (bitarr = 0; bitarr < 0xfffffffffff; bitarr=bitarr+0xffffff)
	{
		if (BitArrayResetAll(bitarr) != 0)
		{
			++rest_all_failed_tests;
		}
	}
	printf(rest_all_failed_tests ? RED "Num of TestBitArrayResetAll cases failed: %ld\n" RESET : GREEN "All TestBitArrayResetAll Tests Passed!\n" RESET, rest_all_failed_tests);

}

void TestBitArrayGetValue()
{
	bit_array_t i = 0;
	size_t failed_tests = 0;
	printf("BitArrayGetValue Started\n");
	for (i = 0; i < 64; ++i)
	{
		if (BitArrayGetValue((bit_array_t)1 <<  i, i) != 1)
		{
			++failed_tests;
		}
	}
	printf(failed_tests ? RED "Num of TestBitArraySetAll cases failed: %ld\n" RESET : \
						  GREEN "All TestBitArraySetAll Tests Passed!\n" RESET, failed_tests );

}

void TestToString()
{
	bit_array_t cases[] = {
		14236,\
		24582,\
		245824578,\
		2457245752,\
		4563246,\
		45745745,\
		483682547,\
		453245835,\
		45738356873,\
		3457383658,\
		34567346834568357,\
		345678345673457,\
		345673863567};

	char* expected[] = {
		"0000000000000000000000000000000000000000000000000011011110011100",\
		"0000000000000000000000000000000000000000000000000110000000000110",\
		"0000000000000000000000000000000000001110101001101111110001000010",\
		"0000000000000000000000000000000010010010011101101001100000111000",\
		"0000000000000000000000000000000000000000010001011010000100101110",\
		"0000000000000000000000000000000000000010101110100000011001010001",\
		"0000000000000000000000000000000000011100110101000110100011110011",\
		"0000000000000000000000000000000000011011000000111111101110001011",\
		"0000000000000000000000000000101010100110001101111111000010001001",\
		"0000000000000000000000000000000011001110000100110111110011101010",\
		"0000000001111010110011101101000110011100111001101111010010100101",\
		"0000000000000001001110100110010010000011000000000001101011110001",\
		"0000000000000000000000000101000001111011110001001001000110001111"};
		
	size_t failed_tests = 0;
	char str[64];
	size_t i = 0;
	
	printf("TestToString Started\n");

	for (i=0; i<13; ++i)
	{
		if (strcmp(BitArrayToString(cases[i], str),expected[i])!=0)
		{
			++failed_tests;
			printf("case[%ld] - %ld is not %s\n", i, cases[i], expected[i]);
		}
	}
	printf(failed_tests ? RED "Num of TestToString cases failed: %ld\n" RESET : \
						  GREEN "All TestToString Tests Passed!\n" RESET, failed_tests );

}

void TestBitArrayFlipBit()
{
	bit_array_t i = 0;
	size_t failed_tests = 0;
	
	printf("TestBitArrayFlipBit Started\n");
	for (i = 0; i < 64; ++i)
	{
		if (BitArrayFlipBit((bit_array_t)1 <<  i, i) != 0)
		{
			++failed_tests;
		}
	}
	printf(failed_tests ? RED "Num of TestBitArrayFlipBit cases failed: %ld\n" RESET : \
						  GREEN "All TestBitArrayFlipBit Tests Passed!\n" RESET, failed_tests );

}

void TestBitArrayMirror()
{
	bit_array_t cases[] = {0x00000000ffffffff,
							0x0000ffff0000ffff,
							0x00ff00ff00ff00ff,
							0x0f0f0f0f0f0f0f0f,
							0x3333333333333333,
							0x5555555555555555};

	bit_array_t expected[] = {0xffffffff00000000,
						0xffff0000ffff0000,
						0xff00ff00ff00ff00,
						0xf0f0f0f0f0f0f0f0,
						0xcccccccccccccccc,
						0xaaaaaaaaaaaaaaaa};
		
	size_t failed_tests = 0;
	size_t i = 0;
	
	printf("TestBitArrayMirror Started\n");

	for (i=0; i<6; ++i)
	{
		if (BitArrayMirror(cases[i]) != expected[i])
		{
			++failed_tests;
			printf("case[%ld] - %lu is not %lu\n", i, BitArrayMirror(cases[i]), expected[i]);
		}
	}
	printf(failed_tests ? RED "Num of TestBitArrayMirror cases failed: %ld\n" RESET : \
						  GREEN "All TestBitArrayMirror Tests Passed!\n" RESET, failed_tests );

}

void TestBitArrayRotateRight_BitArrayRotateLeft()
{
	bit_array_t bitarr = 0x9C3E07F00FF8007F;
	size_t left_failed_tests = 0;
	size_t right_failed_tests = 0;
	size_t i = 0;
	
	printf("TestBitArrayRotateRight Started\n");

	for (i = 0; i < 300; ++i)
	{
		if (BitArrayRotateRight(BitArrayRotateLeft(bitarr, i), i) != bitarr)
		{
			++right_failed_tests;
			printf("case[%ld] failed\n", i);
		}
	}
	
	printf(right_failed_tests ? RED "Num of TestBitArrayRotateRight cases failed: %ld\n" RESET : \
						  GREEN "All TestBitArrayRotateRight Tests Passed!\n" RESET, right_failed_tests );
						  
	printf("TestBitArrayRotateLeft Started\n");
	for (i = 0; i < 300; ++i)
	{
		if (BitArrayRotateLeft(BitArrayRotateRight(bitarr, i), i) != bitarr)
		{
			++left_failed_tests;
			printf("case[%ld] failed\n", i);
		}
	}

	printf(left_failed_tests ? RED "Num of TestBitArrayRotateLeft cases failed: %ld\n" RESET : \
						  GREEN "All TestBitArrayRotateLeft Tests Passed!\n" RESET, left_failed_tests );					  
}

void TestBitArrayCountSet_Unset_Bits()
{
	bit_array_t cases[] = {
								0x0000000000000000,
								0x0000000000000001,
								0x0000000000000003,
								0x0000000000000007,
								0x000000000000000F,
								0x00000000000000FF,
								0x000000000000FFFF,
								0x00000000FFFFFFFF,
								0xFFFFFFFFFFFFFFFF,
								0x8000000000000000,
								0x5555555555555555,
								0xAAAAAAAAAAAAAAAA,
								0x0F0F0F0F0F0F0F0F,
								0xF0F0F0F0F0F0F0F0,
								0x00FF00FF00FF00FF,
								0xFF00FF00FF00FF00,
								0x0000FFFF0000FFFF,
								0xFFFF0000FFFF0000,
								0x123456789ABCDEF0,
								0xFEDCBA9876543210
							};

	size_t expected[] = {0, 1, 2, 3, 4, 8, 16, 32,64, 1, 32, 32, 32, 32,32,32,32,32,32,32};
	size_t failed_tests = 0;
	size_t i = 0;
	
	printf("TestBitArrayCountSetBits Started\n");

	for (i=0; i<21; ++i)
	{
		if (BitArrayCountSetBits(cases[i]) != expected[i])
		{
			++failed_tests;
			printf("case[%ld] - %lu is not %lu\n", i, BitArrayCountSetBits(cases[i]), expected[i]);
		}
	}
	printf(failed_tests ? RED "Num of TestBitArrayCountSetBits cases failed: %ld\n" RESET : \
						  GREEN "All TestBitArrayCountSetBits Tests Passed!\n" RESET, failed_tests );
	
	
	printf("TestBitArrayCountUnsetBits Started\n");
	failed_tests = 0;
	for (i=0; i<21; ++i)
	{
		if (BitArrayCountUnsetBits(cases[i]) != 64-expected[i])
		{
			++failed_tests;
			printf("case[%ld] - %lu is not %lu\n", i, BitArrayCountSetBits(cases[i]), expected[i]);
		}
	}
	printf(failed_tests ? RED "Num of TestBitArrayCountUnsetBits cases failed: %ld\n" RESET : \
						  GREEN "All TestBitArrayCountUnsetBits Tests Passed!\n" RESET, failed_tests );
						  
						  
						  
}

void TestBitArrayMirrorLUT()
{
	bit_array_t cases[] = {0x00000000ffffffff,
							0x0000ffff0000ffff,
							0x00ff00ff00ff00ff,
							0x0f0f0f0f0f0f0f0f,
							0x3333333333333333,
							0x5555555555555555};

	bit_array_t expected[] = {0xffffffff00000000,
						0xffff0000ffff0000,
						0xff00ff00ff00ff00,
						0xf0f0f0f0f0f0f0f0,
						0xcccccccccccccccc,
						0xaaaaaaaaaaaaaaaa};
		
	size_t failed_tests = 0;
	size_t i = 0;
	
	printf("TestBitArrayMirrorLUT Started\n");

	for (i=0; i<6; ++i)
	{
		if (BitArrayMirrorLUT(cases[i]) != expected[i])
		{
			++failed_tests;
			printf("case[%ld] - %lu is not %lu\n", i, BitArrayMirrorLUT(cases[i]), expected[i]);
		}
	}
	printf(failed_tests ? RED "Num of TestBitArrayMirrorLUT cases failed: %ld\n" RESET : \
						  GREEN "All TestBitArrayMirrorLUT Tests Passed!\n" RESET, failed_tests );
}

void TestBitArrayCountSetBitsLUT()
{
	bit_array_t cases[] = {
								0x0000000000000000,
								0x0000000000000001,
								0x0000000000000003,
								0x0000000000000007,
								0x000000000000000F,
								0x00000000000000FF,
								0x000000000000FFFF,
								0x00000000FFFFFFFF,
								0xFFFFFFFFFFFFFFFF,
								0x8000000000000000,
								0x5555555555555555,
								0xAAAAAAAAAAAAAAAA,
								0x0F0F0F0F0F0F0F0F,
								0xF0F0F0F0F0F0F0F0,
								0x00FF00FF00FF00FF,
								0xFF00FF00FF00FF00,
								0x0000FFFF0000FFFF,
								0xFFFF0000FFFF0000,
								0x123456789ABCDEF0,
								0xFEDCBA9876543210
							};

	size_t expected[] = {0, 1, 2, 3, 4, 8, 16, 32,64, 1, 32, 32, 32, 32,32,32,32,32,32,32};
	size_t failed_tests = 0;
	size_t i = 0;
	
	printf("TestBitArrayCountSetBitsLUT Started\n");

	for (i=0; i<21; ++i)
	{
		if (BitArrayCountSetBitsLUT(cases[i]) != expected[i])
		{
			++failed_tests;
			printf("case[%ld] - %lu is not %lu\n", i, BitArrayCountSetBitsLUT(cases[i]), expected[i]);
		}
	}
	printf(failed_tests ? RED "Num of TestBitArrayCountSetBitsLUT cases failed: %ld\n" RESET : \
						  GREEN "All TestBitArrayCountSetBitsLUT Tests Passed!\n" RESET, failed_tests );
}





	
	
int main()
{
	TestBitArrayModifyBit();
	TestBitArraySetResetAll();
	TestBitArrayGetValue();
	TestToString();
	TestBitArrayFlipBit();
	TestBitArrayMirror();
	TestBitArrayRotateRight_BitArrayRotateLeft();
	TestBitArrayCountSet_Unset_Bits();
	TestBitArrayMirrorLUT();
	TestBitArrayCountSetBitsLUT();
	return 1;
}

