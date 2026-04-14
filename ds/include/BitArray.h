#ifndef __BIT_ARRAY_H__
#define __BIT_ARRAY_H__

#include <stddef.h> /*size_t*/

typedef size_t bit_array_t;

/**
 * Function Name: BitArrayModifyBit
 * 
 * Description:
 *   Modifies bit in position pos in bit array to mode
 * 
 * Parameters:
 *   @param bitarr - bit array
 *   @param pos - position to change in the array. Must be from 0 to 31 or 63 (depending on architecture)
 *   @param mode - 0 / 1 to set the bit to
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Modified bit array
 */
bit_array_t BitArrayModifyBit(bit_array_t bitarr, size_t pos, int mode);

/**
 * Function Name: BitArraySetBit
 * 
 * Description:
 *   Sets bit in position pos in bit array to 1
 * 
 * Parameters:
 *   @param bitarr - bit array
 *   @param pos - position to change in the array. Must be from 0 to 31 or 63 (depending on architecture)
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Modified bit array
 */
bit_array_t BitArraySetBit(bit_array_t bitarr, size_t pos);

/**
 * Function Name: BitArrayResetBit
 * 
 * Description:
 *   Resets bit in position pos in bit array to 0
 * 
 * Parameters:
 *   @param bitarr - bit array
 *   @param pos - position to change in the array. Must be from 0 to 31 or 63 (depending on architecture)
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Modified bit array
 */
bit_array_t BitArrayResetBit(bit_array_t bitarr, size_t pos);

/**
 * Function Name: BitArraySetAll
 * 
 * Description:
 *   Sets all bits in bit array to 1
 * 
 * Parameters:
 *   @param bitarr - bit array 
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Modified bit array
 */
bit_array_t BitArraySetAll(bit_array_t bitarr);

/**
 * Function Name: BitArrayResetAll
 * 
 * Description:
 *   Resets all bits in bit array to 0
 * 
 * Parameters:
 *   @param bitarr - bit array 
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Modified bit array
 */
bit_array_t BitArrayResetAll(bit_array_t bitarr);

/**
 * Function Name: BitArrayGetValue
 * 
 * Description:
 *   Get bit value
 * 
 * Parameters:
 *   @param bitarr - bit array
 *   @param pos - position to change in the array. Must be from 0 to 31 or 63 (depending on architecture)
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Bit in position
 */
int BitArrayGetValue(bit_array_t bitarr, size_t pos);

/**
 * Function Name: BitArrayToString
 * 
 * Description:
 *   Returns string representation of bit array in bit format
 * 
 * Parameters:
 *   @param bitarr - bit array
 *   @param str - string to insert result
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   String representation of bit array
 */
char* BitArrayToString(bit_array_t bitarr, char* str);

/**
 * Function Name: BitArrayFlipBit
 * 
 * Description:
 *   Flips bit in position pos in bit array
 * 
 * Parameters:
 *   @param bitarr - bit array
 *   @param pos - position to change in the array. Must be from 0 to 31 or 63 (depending on architecture)
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Modified bit array
 */
bit_array_t BitArrayFlipBit(bit_array_t bitarr, size_t pos);

/**
 * Function Name: BitArrayMirror
 * 
 * Description:
 *   Mirrors bit array
 * 
 * Parameters:
 *   @param bitarr - bit array
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Modified bit array
 */
bit_array_t BitArrayMirror(bit_array_t bitarr);

/**
 * Function Name: BitArrayRotateRight
 * 
 * Description:
 *   Rotates bit array right n times
 * 
 * Parameters:
 *   @param bitarr - bit array
 *   @param n - amount of bits to rotate. If n is higher than bit amount, it will count as modulo 64.
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Modified bit array
 */
bit_array_t BitArrayRotateRight(bit_array_t bitarr, size_t n);

/**
 * Function Name: BitArrayRotateLeft
 * 
 * Description:
 *   Rotates bit array left n times
 * 
 * Parameters:
 *   @param bitarr - bit array
 *   @param n - amount of bits to rotate. If n is higher than bit amount, it will count as modulo 64.
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Modified bit array
 */
bit_array_t BitArrayRotateLeft(bit_array_t bitarr, size_t n);

/**
 * Function Name: BitArrayCountSetBits
 * 
 * Description:
 *   Counts amount of set bits in bit array
 * 
 * Parameters:
 *   @param bitarr - bit array
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Amount of set bits
 */
size_t BitArrayCountSetBits(bit_array_t bitarr);

/**
 * Function Name: BitArrayCountUnsetBits
 * 
 * Description:
 *   Counts amount of unset bits in bit array
 * 
 * Parameters:
 *   @param bitarr - bit array
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Amount of unset bits
 */
size_t BitArrayCountUnsetBits(bit_array_t bitarr);

/**
 * Function Name: BitArrayMirrorLUT
 * 
 * Description:
 *   Mirrors bit array using LUT
 * 
 * Parameters:
 *   @param bitarr - bit array
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Modified bit array
 */
bit_array_t BitArrayMirrorLUT(bit_array_t bitarr);

/**
 * Function Name: BitArrayCountSetBitsLUT
 * 
 * Description:
 *   Counts amount of set bits in bit array using LUT
 * 
 * Parameters:
 *   @param bitarr - bit array
 * 
 * Space/Time Complexity: O(1)
 *
 * Returns:
 *   Amount of set bits
 */
size_t BitArrayCountSetBitsLUT(bit_array_t bitarr);

#endif /*__BIT_ARRAY_H__*/