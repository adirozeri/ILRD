#include "ex6.h"

int main()
{
	int a, b;
	a = 1;
	b = 2;

	printf("before swap a = %d, b = %d\n", a, b);
	Swap(&a, &b);
	printf("after  swap a = %d, b = %d\n", a, b);
	return 1;
}

