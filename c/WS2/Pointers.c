#include "Pointers.h"

int Swap(int *a, int *b)
{
	int temp;
	
	temp = *a;
	*a = *b;
	*b = temp;
	
	return 1;
}


int CopyArray(int *src_array, int *dest_array, size_t size)
{
	size_t i;
	
	assert(src_array != NULL);
	
	for (i=0; i < size; i++)
	{
		dest_array[i] = src_array[i];
	}
	
	return 1;
}


void PrintAddresses()
{
	static int s_i = 7;
	int i = 7;
	
	int *ptr1 = &s_i;
	int *ptr2 = &i;
	
	int **ptr3 = &ptr2;
	
	int *ptr4 = (int *)malloc(sizeof(int));
	
	printf("ptr1 = %p  \n",(void *)ptr1);
		
	printf("ptr2 = %p \n",(void *)ptr2);
	printf("*ptr2 = %d \n",*ptr2);
	
		

	printf("ptr3 = %p\n",(void *)ptr3);	
	
	printf("*ptr3 = %p\n",(void *)*ptr3);
	
	printf("**ptr3 = %d\n",**ptr3);		
	


	printf("ptr4 = %p \n",(void *)ptr4);
	
	free(ptr4);

}


void SwapSizeT(size_t *a, size_t *b)
{
	size_t tmp;
	
	tmp = *a;
	*a = *b;
	*b = tmp;
}

void SwapSizeTAstrix(size_t **a, size_t **b)
{
	SwapSizeT(*a, *b);
}

size_t StringLen(const char *s)
{
	
	size_t count = 0;
	while (*s != '\0')
	{
		count++;
		s++;
	}
	
	return count;
}


int StringCmp(const char *s1, const char *s2)
{

	while (*s1 != '\0' && *s2 != '\0' && *s1 == *s2)
	{
		s1++;
		s2++;			
	}
	return *s1 - *s2;

}





























