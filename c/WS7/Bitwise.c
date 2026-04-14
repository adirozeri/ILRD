/************************
* Author: Adir Ozeri
* Reviewer: 
* Date: 
************************/
#include "Bitwise.h"

long Pow2(unsigned int x, unsigned int y)
{
	return x << y;
}

int IsPowOfTwoWithLoop(unsigned int n)
{
	int bit = 0;
	while ((bit < 2) && (((n >> bit) & 1 )!= 0))
	{
		++bit;
	}
	
	return bit == 1 ? 1 : 0;
}

int IsPowOfTwoWithoutLoop(unsigned int n)
{
	
	return (n & (n-1)) == 0;
}

int AddOne(int n)
{
	int i;
	
	i = 0;
	while (((n >> i) & 1) == 1 )
	{
		n ^= (1 << i);
		i++;
	}
	n |= (1 << i);
	return n;
	
}

void ThreeBitsOn(const unsigned int arr[], size_t size)
{
	size_t count, bit_location;
	size_t i = 0;
	
	for (i = 0; i < size; ++i)
	{
		count = 0;
		bit_location = 0;
		while ((arr[i] >> bit_location) != 0)
		{
			if (((arr[i] >> bit_location) & 1 ) == 1)
			{				
				++count;
			}
			if (3 < count)
			{
				break;
			}
			++bit_location;
		}
		if (count == 3)
		{
			printf("%d\n", arr[i]);
		}
	}
}

unsigned char ByteMirrorWithLoop(unsigned char byte)
{
	unsigned char res = 0;
	size_t i = 0;
	
	while (i < 8)
	{
		res = (res << 1) + ((byte >> i++) & 1);
		
	}
	
	return res;
}

unsigned char ByteMirrorWithoutLoop(unsigned char byte)
{
	char phase1, phase2, phase3;
	char mask1 = 15; /*00001111*/
	char mask2 = 51; /*00110011*/
	char mask3 = 85; /*01010101*/
	
	phase1 = (byte & mask1) << 4 | (byte >> 4);
	
	phase2 = (phase1 & mask2) << 2 | ((phase1  & (mask2 << 2)) >> 2);
	
	phase3 = ((phase2 & mask3) << 1) | ((phase2 & (mask3 << 1)) >> 1);
	
	return phase3;
}

int CheckSecondAndSixthBits(const unsigned char byte)
{
	return (byte & 34) == 34;
}

int CheckSecondOrSixthBits(const unsigned char byte)
{
	return ((byte & 2) | (byte & 32)) > 0;
}

unsigned char SwapThirdAndFifthBits(unsigned char byte)
{
	int only_a_shift_to_b, only_b_shift_to_a,only_a_b_swapped ,no_a_no_b, a_b_swapped;
	
	only_a_shift_to_b = (byte & 4) << 2;
	only_b_shift_to_a = (byte & 16) >> 2;
	
	only_a_b_swapped = only_a_shift_to_b | only_b_shift_to_a;
	
	no_a_no_b = byte & 235;
	
	a_b_swapped = only_a_b_swapped | no_a_no_b;
	
	return a_b_swapped;
}

void SwapBitwise(unsigned char* a, unsigned char* b)
{
	*a ^= *b;
	*b ^= *a;
	*a ^= *b;
}

int CountSetBitsWithLoop(int n)
{	
	size_t count = 0;
	size_t i = 0;
	
	while (n >> i != 0)
	{
		if (((n >> i) & 1) == 1)
		{
			count++;
		}
		++i;
	}
	
	return count;
}

unsigned int ClosestDivisibleBySixteen(unsigned int n)
{
	return (n >> 4) << 4;
}

int CountSetBitsWithoutLoop(int n)
{
	int res = 0;
	int mask = 15;
	int sets_count[16] = {0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4};
	
	res += sets_count[(n >> 0) & mask];
	res += sets_count[(n >> 4) & mask];
	res += sets_count[(n >> 8) & mask];
	res += sets_count[(n >> 12) & mask];
	res += sets_count[(n >> 16) & mask];
	res += sets_count[(n >> 20) & mask];
	res += sets_count[(n >> 24) & mask];
	res += sets_count[(n >> 28) & mask];

	return res;
}

void FloatAnalysis(float num)
{
	int* p_f_to_i;
	p_f_to_i = (int*)&num;
	printf("%d\n",*p_f_to_i);
}
