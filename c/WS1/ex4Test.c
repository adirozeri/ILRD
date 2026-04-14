#include "ex4.h"

int main()
{
	int n;


	n=5;
	printf("\n10^%d = %d\n", n, (int) Pow(n));
	

	n=0;
	printf("\n10^%d = %f\n", n, Pow(n));
	

	n=-5;
	printf("\n10^%d = %.10f\n", n,  Pow(n));

	return 1;
}
