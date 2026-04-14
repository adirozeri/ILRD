#include "Arrays.h"
#include <complex.h>
#include <string.h>
#include <ctype.h> /* tolower() */


static char* StringToLower(char* str)
{
	char* lower_str;
	size_t k = 0;
	
	while (*str)
	{
		++str;
		++k;
	}
	
	lower_str = (char*)malloc(k * sizeof(char));
	assert(lower_str);
	
	str = str - k;
	while (*str)
	{
		*lower_str = tolower(*str);
		++lower_str;
		++str;
	}
	
	return (lower_str - k);
	
	
}

int InitJosephus(int *arr, size_t num)
{
	int i = 0;
	while (i < (int) num)
	{
		arr[i] = (i+1) % num;
		++i;
	}
	
	return 0;
}

int JosephusProblem(size_t num)
{
	
	int i;
	int *arr = (int *)malloc(num * sizeof(int));
	assert(arr);
	
	InitJosephus(arr, num);
	

	i = 0;
	while (i != arr[i])
	{
		arr[i] = arr[arr[i]];
		i = arr[i];
	}
	i=arr[i] + 1;
	free(arr);
	
	return i;
}


void PrintDataTypes()
{
	printf("Type\t\t\tSize (bytes)\n");
    printf("----\t\t\t------------\n");
    
    printf("char\t\t\t%ld\n", sizeof(char));
    printf("signed char\t\t%ld\n", sizeof(signed char));
    printf("unsigned char\t\t%ld\n", sizeof(unsigned char));
    printf("short\t\t\t%ld\n", sizeof(short));
    printf("signed short\t\t%ld\n", sizeof(signed short));
    printf("unsigned short\t\t%ld\n", sizeof(unsigned short));
    printf("int\t\t\t%ld\n", sizeof(int));
    printf("signed int\t\t%ld\n", sizeof(signed int));
    printf("unsigned int\t\t%ld\n", sizeof(unsigned int));
    printf("long\t\t\t%ld\n", sizeof(long));
    printf("signed long\t\t%ld\n", sizeof(signed long));
    printf("unsigned long\t\t%ld\n", sizeof(unsigned long));
    printf("float\t\t\t%ld\n", sizeof(float));
    printf("double\t\t\t%ld\n", sizeof(double));
    printf("long double\t\t%ld\n", sizeof(long double));
    printf("void *\t\t\t%ld\n", sizeof(void *));
    printf("int *\t\t\t%ld\n", sizeof(int *));
    printf("char *\t\t\t%ld\n", sizeof(char *));
    printf("size_t\t\t\t%ld\n", sizeof(size_t));
  
    

}
int Environment(char** envp)
{
	char** lower_envp;
	char** envs_start;
	size_t total_vars = 0;
	
	while (*envp)
	{
		++envp;
		++total_vars;
	}
	
	lower_envp = (char **)malloc((total_vars + 1) * sizeof(char *));
	assert(lower_envp);
	
	envs_start = lower_envp;
	
	envp = envp - total_vars;
	while (*envp)
	{
		*lower_envp = StringToLower(*envp);
		++envp;
		++lower_envp;
	}
	
	
	
	lower_envp = lower_envp - total_vars;
	while (*lower_envp)
	{
		printf("%s\n", *lower_envp);
		free(*lower_envp);
		*lower_envp = NULL;
		++lower_envp;
	}
	
	free(envs_start);
	envs_start = NULL;
	
	return 0;
	
}