#include "ex3.h"

int StringToHex(char* string)
{
	char* c;

	c = string;
	while (*c != '\0')
	{
		printf("%x",(int) *c);
		c++;
	}
	printf("\n");
	return 1;
}
