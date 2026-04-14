/*************
* includes
* 3  global functions:
*   void SevenBoom(int from, int to)
*   int IsPalindrome(const char *str)
* 	static int HasSeven(int num)
* 1 static functio:
*	static int HasSeven(int num)

**************/
#include "Pointers2.h"

#include <stdio.h> /* printf */
#include <string.h>/* strlen */

/*************************
* HasSeven returns 1 if 7 exist as digit in num 0 otherwise
**************************/

static int HasSeven(int num)
{
	while (num > 0)
	{
		if (num % 10 == 7)
		{
			return 1;
		}
		num /= 10;
	}
	return 0;
}

/*****************
* returns 1 if char is palindrom 0 otherwise
*****************/
int IsPalindrome(const char *str)
{
	char* end;
	end = (char*)str;
	
	while (*end != '\0')
	{
		++end;
	}
	--end;
	
	while ((*end == *str) && (str < end))
	{
		--end;
		++str;
	}
	
		
	return (end <= str) ? 1 : 0;
}

/*****************
* prints each num between from and to (inclusive for both)
* for nums that are multiples of 7 or numns that 7 is a digit in num prints BOOM
* other numns prints the num
* values are seperated by spaces
* uses HasSeven
*******************/

void SevenBoom(int from, int to)
{
	while (from <= to)
	{
		if ((from % 7 == 0) || (HasSeven(from)))
			{
				printf("BOOM ");
			}
		else
		{
			printf("%d ",from);
		} 
		++from;
	}
	printf("\b\n");
}

/***********************
* removes consecutives spaces . only one space will be remained.
* does not remove haed and tail spaces yet (TBD)
* uses slow and fast indicator
* slow is the indicator to which the char pointed by fast will be copied to
* returns destanation of the string created
* in place 
* O(n) n=string size
* resulting sring will be shortebed an complemented with $
* example:
*              str = "   12    34    56       78    123456789   "
* SpaceReview(str) = " 12 34 56 78 123456789 $$$$$$$$$$$$$$$$$$$"
***********************/
char *SpaceReview(char *str)
{
	int slow, fast, str_size;
	char *str_start = str;
	slow = 0;
	fast = 0;
	str_size = strlen(str);
	
	while (fast < str_size)
	{

		while (str[fast] != ' ' && fast < str_size)
		{

			str[slow] = str[fast];
			++slow;
			++fast;
		}
		if (fast < str_size)
		{	
			str[slow]= ' ';	
			slow = slow + 1;
			fast = fast + 1;
		}
		else
		{
			break;
		}

		while (str[fast] == ' ' && fast < str_size)
		{	

			++fast;
		}
	}
	
	while (slow < str_size)
	{

		str[slow] = '$';
		++slow;
	}
	
	

	return str_start;

}

















