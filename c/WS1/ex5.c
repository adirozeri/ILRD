#include "ex5.h"

int Reverse(int n)
{
	
	int sum, new_digit, is_n_pos;

	new_digit = 0;
	sum = 0;
	is_n_pos = 1;

	if (n < 0)
	{
		n = -n;
		is_n_pos = -1;
	}

	while (n>0)
	{
		new_digit = n % 10;
		n = n / 10;
		sum = (sum * 10 + new_digit) * 1;
	}
	sum =  is_n_pos * sum;
	
	return sum;
}


