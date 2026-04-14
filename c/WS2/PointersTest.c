#include "Pointers.h"
void PrintArrays(int *src_ar, int *dest_array, size_t size)
	{
		size_t i;
		
		printf("{");
		for (i=0; i < size; i++)
		{
			printf("%d,",src_ar[i]);
		}
		printf("\b}\n");
		
		/* copied array printout*/
		printf("{");
		for (i=0; i < size; i++)
		{
			printf("%d,",dest_array[i]);
		}
		printf("\b}\n");
	}
	
void TestArrayCpy()
{
	
	
	size_t size = 4;
	int src_data[] = {1,2,3,4};
	int dest_array[] = {1,2,3,4};
	int *src_array = src_data;
	/*
	int *src_array_null = NULL;
	*/
	CopyArray(src_array, dest_array,  size);
	PrintArrays(src_array, dest_array, size);
	
	/*
	size = 0;
	
	CopyArray(src_array_null, dest_array,  size);
	PrintArrays(src_array_null, dest_array, size);
	*/
}

void TestSwap()
{
	int a,b;
	a=1;
	b=2;
	
	printf("a=%d, b=%d\n", a, b);
	Swap(&a, &b);
	printf("a=%d, b=%d\n", a, b);
	

}

void TestSwapSizeT()
{
	size_t a = 1;
	size_t b = 2;

	
	printf("a=%ld, b=%ld\n", a, b);
	SwapSizeT(&a, &b);
	printf("a=%ld, b=%ld\n", a, b);
	
	
}

void TestSwapSizeTAstrix()
{
	size_t *a;
	size_t *b;
	
	size_t aa = 1;
	size_t bb = 2;
	
	a = &aa;
	b = &bb;
	
	printf("a=%ld, b=%ld\n", *a, *b);
	SwapSizeTAstrix(&a, &b);
	printf("a=%ld, b=%ld\n", *a, *b);
	
	
}

void TestStrLen()
{
	const char *str1 = "";
	const char *str2 = "a";
	const char *str3 = "aa";
	const char *str4;
	
	
	printf("str1 = %s, StringLen = %ld\n", str1, StringLen(str1));
	printf("str1 = %s, strlen = %ld\n", str1, strlen(str1));
	
	printf("str2 = %s, StringLen = %ld\n", str2, StringLen(str2));
	printf("str2 = %s, strlen = %ld\n", str2, strlen(str2));
	
	printf("str3 = %s, StringLen = %ld\n", str3, StringLen(str3));
	printf("str3 = %s, strlen = %ld\n", str3, strlen(str3));

	printf("str4 = %s, StringLen = %ld\n", str4, StringLen(str4));
	printf("str4 = %s, strlen = %ld\n", str4, strlen(str4));
}

void TestStringCmp()
{
	/*
	const char *str1 = "123";
	const char *str2 = "1234";
	const char *str3 = "123";
	const char *str4;
	*/
	int i, j;
	int size;
	char* strings[] = {"a","aa","ab","","aab","abbb","#$F","R\ng","\b\n\r"};
	size = sizeof(strings)/sizeof(strings[0]);
	
	printf("Failed cases: (shuld show nothing)\n");
	for (i = 0; i < size; i++)
		for (j = 0; j < size; j++)
		{
			if 	(StringCmp(strings[i], strings[j]) != strcmp(strings[i], strings[j])) 
			{
				printf("str1 = %s str2 = %s => StringCmp = %d\n", strings[i], strings[j], StringCmp(strings[i], strings[j]));
				printf("str1 = %s str2 = %s =>    strcmp = %d\n", strings[i], strings[j],    strcmp(strings[i], strings[j]));
			}
		}
	printf("End failed cases.\n");
		
	
}

int main()
{
	/*
	Swap test
	*/
	printf("Swap Tests:\n");
	TestSwap();
	printf("End Swap Tests:\n\n\n");	
	/*
	source array printout
	*/
	printf("Array copy Tests:\n");
	TestArrayCpy();
	printf("End Array copy Tests:\n\n\n");
	/*
	print addresses
	*/
	printf("Print addresses \n");
	PrintAddresses();
	printf("End print addresses \n\n\n");
	/*
	swap size t
	*/	
	printf("TestSwapSizeT:\n");
	TestSwapSizeT();
	printf("End TestSwapSizeT:\n\n\n");

	/*
	swap size t astrix
	*/	
	printf("TestSwapSizeTAstrix:\n");
	TestSwapSizeTAstrix();
	printf("End TestSwapSizeTAstrix:\n\n\n");
	
	
	/*
	Test strlen
	*/
	printf("TestStrLen:\n");
	TestStrLen();
	printf("End TestStrLen:\n\n\n");

	
	/*
	Test stringcompare
	*/
	printf("TestStringCmp:\n");
	TestStringCmp();
	printf("End TestStringCmp:\n\n\n");

	return 1;
}

