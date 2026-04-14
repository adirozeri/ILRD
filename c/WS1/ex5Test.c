#include "ex5.h"

int main()
{
	size_t i, size;
	int rev_value;
	int cases[] = {1230,1234,1,0,-1,-1230,1234};
	
	size = 7;	

	
	for (i=0; i < size; i++)
	{
		rev_value = Reverse(cases[i]);
		printf("Original number = %d, Reversed number = %d\n", cases[i], rev_value);	
	}
	
	return 1;
}

