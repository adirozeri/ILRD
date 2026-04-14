#include "ex4.h"

float Pow(int n)
{
	size_t i;
	size_t is_n_pos;
	int ans = 1;

	is_n_pos = 1;
	i=0;
	
	if (n < 0)
	{
		n = -n;
		is_n_pos = 0;
	}
	
	for (i=0; i < (size_t) n; i++)
	{
		ans = ans * 10;
	}

	return is_n_pos == 0 ? (float) 1/ans : ans;
}

