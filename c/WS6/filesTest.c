#include "files.h"

int main(int argc, char* argv[])

{
	
	PrintWithStructArray();
	if (argv[1] != NULL)
	{
		Logger(argv[1]);		
	}
	else
	{
		printf("No file name provided. please run again with file name.\n");
	}
	
	(void)argc;
	
	return 0;
}