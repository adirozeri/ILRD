#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "Atoi.h"

#define INT_MAX 2147483647
#define INT_MIN -2147483648
#define SUCCESS 0
#define IS_LITTLE_ENDIAN (*(short*)"\x1\0" == 1)

static char digit_LUT[36] = "0123456789abcdefghijklmnopqrstuvwxyz";
static int CharToDigit(char c);
static int IsLowerthanMinInt(int res, int digit, size_t base);
static int IsHigherThanMaxInt(int res, int digit, size_t base);
static int IsCharInBaseRange(char ch, size_t base);

char *ItoaBase10(const int value, char* out_str)
{
	int  temp_value, abs_value;
	size_t write_index;
	
	size_t start_index = 0;
	size_t total_length = 0;
		
	if (value < 0)
	{
		abs_value = -value;
		out_str[0] = '-';
		++total_length;
		start_index=1;
	}
	else
	{
		abs_value = value;
	}
	
	temp_value = abs_value;
	do
	{
		temp_value /= 10;
		++total_length;
		
	}
	while (temp_value != 0);
	
	temp_value = abs_value;
	write_index = total_length;
	
	while (start_index < write_index)
	{
		out_str[write_index-1] = (char)(temp_value % 10 + '0');
		temp_value /= 10;
		--write_index;
		
	}
	out_str[total_length] = '\0';
	return out_str;

}

int AtoiBase10(const char *input)/* str to int */
{
	int digit, res;
	size_t curr_char_index;
	size_t str_size;
	int sign = 1;
	
	if (input == NULL)
    {
        errno = EINVAL;
        return 0;
    }
	
	str_size = strlen(input);
	
	if (str_size == 0)
    {
        errno = SUCCESS;
        return 0;
    }
	
	curr_char_index = 0;
	if ('-' == input[0])
	{
	
		sign = -1;
		curr_char_index = 1;
	}
	
	res = 0;
	while (curr_char_index < str_size && IsCharInBaseRange(input[curr_char_index], 10))
	
	{
		digit = input[curr_char_index] - 48;
		if (1)
		{
			
			if (sign == 1 && (INT_MAX - digit)/10  < res)
			{
				errno = ERANGE;
				return 0;
			}
			
			if ((sign == -1) && (res > -(INT_MIN / 10) || (res == -(INT_MIN / 10) && digit > -(INT_MIN % 10))))
			{
				errno = ERANGE;
				return 0;
			}
			
			res = (res * 10) + digit;
			++curr_char_index;			
		}
		else
		{
			errno = EINVAL;
			return 0;
		}
	}
	errno = SUCCESS;
	return sign * res;
}

int Atoi(const char *input, const size_t base)
{
	int digit, res;
	size_t curr_char_index;
	size_t str_size;
	int sign = 1;
	
	if (2 > base || 36 < base )
    {
        errno = EINVAL;
        return 0;
    }
	
	if (input == NULL)
    {
        errno = EINVAL;
        return 0;
    }
	
	str_size = strlen(input);
	
	if (str_size == 0)
    {
        errno = EINVAL;
        return 0;
    }
	
	curr_char_index = 0;
	if ('-' == input[0])
	{
		sign = -1;
		curr_char_index = 1;
	}
	
	res = 0;
	while (curr_char_index < str_size && IsCharInBaseRange(input[curr_char_index], base))
	{
		digit = CharToDigit(input[curr_char_index]);
		if (digit != -1)
		{
			if (sign == 1 && (IsHigherThanMaxInt(res, digit, base)))
			{
				errno = ERANGE;
				return 0;
			}
			
			if ((sign == -1) && (IsLowerthanMinInt(res, digit, base)))
			{
				errno = ERANGE;
				return 0;
			}
			
			res = (res * (int)base) + digit;
			++curr_char_index;			
		}
		else
		{
			errno = EINVAL;
			return 0;
		}
	}
	
	return sign * res;
}

char *Itoa(int value, char* out_str, int base)
{
	int  temp_value, abs_value;
	size_t write_index;
	
	size_t start_index = 0;
	size_t total_length = 0;
		
	if (value < 0)
	{
		abs_value = -value;
		out_str[0] = '-';
		++total_length;
		start_index=1;
	}
	else
	{
		abs_value = value;
	}
	
	temp_value = abs_value;
	do
	{
		temp_value /= base;
		++total_length;
		
	}
	while (temp_value != 0);
	
	temp_value = abs_value;
	write_index = total_length;
	
	while (start_index < write_index)
	{
		out_str[write_index-1] = digit_LUT[temp_value % base];
		temp_value /= base;
		--write_index;
		
	}
	out_str[total_length] = '\0';
	return out_str;
}

void OnlyInFirstTwoArray(const char array[], const char white_list[], const char black_list[], const size_t a_size, const size_t w_size, const size_t b_size)
{
	size_t k = 0;
	size_t hash_arr[128] = {0};
	
	for (k = 0; k < a_size; ++k)
	{
		hash_arr[(int)array[k]] = 1;
	}
		
	for (k = 0; k < w_size; ++k)
	{
		hash_arr[(int)white_list[k]] *= 2;
	}
	
	for (k = 0; k < b_size; ++k)
	{
		hash_arr[(int)black_list[k]] = 0;
	}
	
	for (k = 0; k < 128; ++k)
	{
		if (hash_arr[k] == 2)
		{
			printf("%c\n", (char)k);
		}
	}
}

int IsLittleEndian()
{
    char* bytes = "\x1\0";

    return bytes[0] == 1;
}

int IsLittleEndianMacro()
{
	return IS_LITTLE_ENDIAN;
}

static int CharToDigit(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'z') return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    return -1;
}

static int IsCharInBaseRange(char ch, size_t base)
{
	return -1 < CharToDigit(ch) && CharToDigit(ch) < (int)base;
}
static int IsLowerthanMinInt(int res, int digit, size_t base)
{
	return	res > -(INT_MIN / (int)base) || (res == -(INT_MIN / (int)base) && digit > -(INT_MIN % (int)base));
}

static int IsHigherThanMaxInt(int res, int digit, size_t base) 
{
	return (INT_MAX - digit)/(int)base  < res;
}