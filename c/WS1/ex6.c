#include "ex6.h"

int Swap(int *a, int *b)
{
	int tmp;
	
	tmp = *a;
	*a = *b;
	*b = tmp;
	
	return 1;
}
