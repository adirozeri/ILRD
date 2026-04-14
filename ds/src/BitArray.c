/******************************************************************************
File: BitArray.c
Name: Adir Ozeri
Date: 08-10-2025
Reviewer: Yehuda Fridman
******************************************************************************/

#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */
#include <assert.h> /* assert() */
#include <limits.h> /* CHAR_BIT */

#include "BitArray.h"

#define BITS_IN_ARRAY ((sizeof(size_t))*(CHAR_BIT))
#define BIT_MASK (size_t)1
#define LUT_SIZE  ((BIT_MASK) << 8)

static unsigned char mirror_lut[LUT_SIZE] = {0};
static size_t is_mirror_lut_initialized = 0;

static unsigned char count_lut[LUT_SIZE] = {0};
static int is_count_lut_initialized = 0;

/* creates a LUT size LUT_SIZE where each index points to count of set bits for the index value */
static void InitCountLUT();

/* creates a LUT size LUT_SIZE where each index for 0 to CHAR_BIT points to mirror byte  */
static void InitMirrorLUT();

bit_array_t BitArrayModifyBit(bit_array_t bitarr, size_t pos, int mode)
{
	if (0 == mode)
	{
		return BitArrayResetBit(bitarr, pos);
	}
	return BitArraySetBit(bitarr, pos);

}

bit_array_t BitArraySetBit(bit_array_t bitarr, size_t pos)
{
	return (BIT_MASK << pos) | bitarr;
}

bit_array_t BitArrayResetBit(bit_array_t bitarr, size_t pos)
{	
	size_t clear_mask = ~(BIT_MASK << pos);
	return clear_mask & bitarr;
}

bit_array_t BitArraySetAll(bit_array_t bitarr)
{
	(void)bitarr;
	return (bit_array_t)~0;
}

bit_array_t BitArrayResetAll(bit_array_t bitarr)
{
	(void)bitarr;
	return (bit_array_t)0;
}

int BitArrayGetValue(bit_array_t bitarr, size_t pos)
{
	return (int)((bitarr >> pos) & 1);
}

char* BitArrayToString(bit_array_t bitarr, char* str)
{
	size_t i = 0;
	
	assert(NULL != str);
    

	for (i = 0; i < BITS_IN_ARRAY; ++i)
	{
		str[BITS_IN_ARRAY - 1 - i] = '0' + ((bitarr >> i)&1); 
	}
	str[BITS_IN_ARRAY] = '\0';
		
	return str;
}

bit_array_t BitArrayFlipBit(bit_array_t bitarr, size_t pos)
{
	return (BIT_MASK << pos) ^ bitarr;
}

bit_array_t BitArrayMirror(bit_array_t bitarr)
{
	size_t mirror;
	const size_t mask1 = 0x00000000ffffffff;
	const size_t mask2 = 0x0000ffff0000ffff;
	const size_t mask3 = 0x00ff00ff00ff00ff;
	const size_t mask4 = 0x0f0f0f0f0f0f0f0f;
	const size_t mask5 = 0x3333333333333333;
	const size_t mask6 = 0x5555555555555555;
	
	mirror = (bitarr & mask1) << 32 | (bitarr >> 32);
	mirror = (mirror & mask2) << 16 | ((mirror  & (mask2 << 16)) >> 16);
	mirror = ((mirror & mask3) << 8) | ((mirror & (mask3 << 8)) >> 8);
	mirror = ((mirror & mask4) << 4) | ((mirror & (mask4 << 4)) >> 4);
	mirror = ((mirror & mask5) << 2) | ((mirror & (mask5 << 2)) >> 2);
	mirror = ((mirror & mask6) << 1) | ((mirror & (mask6 << 1)) >> 1);
	
	return mirror;
}

bit_array_t BitArrayRotateRight(bit_array_t bitarr, size_t n)
{	
	n = n % BITS_IN_ARRAY;
	if (0 == n)
    {
        return bitarr;
    }
	return (bitarr >> n) | (bitarr << ((BITS_IN_ARRAY - n)));
}

bit_array_t BitArrayRotateLeft(bit_array_t bitarr, size_t n)
{
	n = n % BITS_IN_ARRAY;
	if (0 == n)
    {
        return bitarr;
    }
	return (bitarr << n) | (bitarr >> ((BITS_IN_ARRAY - n)));
}

size_t BitArrayCountSetBits(bit_array_t bitarr)
{
	size_t count = 0;
	
	while (bitarr != 0)
	{
		count++;
		bitarr &= bitarr-1;
	}
	
	return count;
}

size_t BitArrayCountUnsetBits(bit_array_t bitarr)
{	
	return BITS_IN_ARRAY - BitArrayCountSetBits(bitarr);
}


bit_array_t BitArrayMirrorLUT(bit_array_t bitarr)
{
	size_t i = 0;
	bit_array_t mirror_bitarr = 0;
	if (0 == is_mirror_lut_initialized)
	{
		InitMirrorLUT();
	}
	
	for (i = 0; i < CHAR_BIT; ++i)
	{
		mirror_bitarr = (mirror_bitarr << CHAR_BIT) | mirror_lut[*(((unsigned char*)&bitarr)+i)];
	}
	
	return mirror_bitarr;
}

size_t BitArrayCountSetBitsLUT(bit_array_t bitarr)
{
	size_t count = 0;
	size_t i = 0;
	
	if (0 == is_count_lut_initialized)
	{
		InitCountLUT();
	}
	
	for (i = 0; i < CHAR_BIT; ++i)
	{
		count += count_lut[*((unsigned char*)&bitarr + i)];
	}
	
	return count;
}

static void InitCountLUT()
{
	unsigned char byte = 0;

	do
	{
		count_lut[byte] = BitArrayCountSetBits(byte);
		++byte;
	} while (byte != 0);
	
	is_count_lut_initialized = 1;
}

static void InitMirrorLUT()
{
	
	unsigned char byte = 0;
	unsigned char mirror = 0;

	const unsigned char mask1 = 0xF;
	const unsigned char mask2 = 0x33;
	const unsigned char mask3 = 0x55;
	
   	do
	{
		mirror = ((byte & mask1) << 4) | (byte >> 4);
		mirror = ((mirror & mask2) << 2) | ((mirror & (mask2 << 2)) >> 2);
		mirror = ((mirror & mask3) << 1) | ((mirror & (mask3 << 1)) >> 1);
		mirror_lut[byte] = mirror;
		++byte;
	} while (byte != 0);
	
	is_mirror_lut_initialized = 1;
}