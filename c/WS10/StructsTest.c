#include <string.h>
#include "Structs.h"

#define EPSILON 0.0001
#define SIZEOF_VAR(x) (size_t)((size_t)(&(x)+1) - (size_t)&(x))
#define SIZEOF_TYPE(t, result) do { t temp; result = SIZEOF_VAR(temp); } while(0)
	
#define IS_F_EQUALES(x,y)  (((x)-(y)) < EPSILON) && (-((x)-(y)) < EPSILON)
void TestAdd()
{
	size_t size, k;
	int addition;
	elem_t arr[10];
	size = 10;
	addition = 2;
	
	InitInt(111, arr);
	InitInt(222, arr + 1);
	InitInt(333, arr + 2);
	InitFloat(444.444, arr + 3);
	InitFloat(555.555, arr + 4);
	InitString("aaa", arr + 5);
	InitString("bbb", arr + 6);
	InitString("ccc", arr + 7);
	InitString("ddd", arr + 8);
	InitString("eee", arr + 9);
	
	k=0;
	while (k < size)
	{
		if ((arr+k)->val != NULL)
		{
			(arr+k)->funcs->Add(arr+k, addition);
		}
		++k;
	}
	
	printf("Test for individual Add function started:\n");
	if (*(int*)&arr[0].val != 113){printf("Wrong int addition\n");}
	if (*(int*)&arr[1].val != 224){printf("Wrong int addition\n");}
	if (*(int*)&arr[2].val != 335){printf("Wrong int addition\n");}
	if (!(IS_F_EQUALES(*(float*)&arr[3].val ,446.444))){printf("Wrong float addition\n");}
	if (!(IS_F_EQUALES(*(float*)&arr[4].val ,557.555))){printf("Wrong float addition\n");}
	if ((strcmp((char*)arr[5].val,"aaa2")!=0)){printf("Wrong string addition\n");}
	if ((strcmp((char*)arr[6].val,"bbb2")!=0)){printf("Wrong string addition\n");}
	if ((strcmp((char*)arr[7].val,"ccc2")!=0)){printf("Wrong string addition\n");}
	if ((strcmp((char*)arr[8].val,"ddd2")!=0)){printf("Wrong string addition\n");}
	if ((strcmp((char*)arr[9].val,"eee2")!=0)){printf("Wrong string addition\n");}
	printf("Test for individual Add function ended with above errors\n");
	
	DeleteAll(arr, size);

	
}

void TestAddAll()
{
	size_t size, k;
	int addition;
	elem_t arr[10];
	size = 10;
	addition = 2;
	
	InitInt(111, arr);
	InitInt(222, arr + 1);
	InitInt(333, arr + 2);
	InitFloat(444.444, arr + 3);
	InitFloat(555.555, arr + 4);
	InitString("aaa", arr + 5);
	InitString("bbb", arr + 6);
	InitString("ccc", arr + 7);
	InitString("ddd", arr + 8);
	InitString("eee", arr + 9);
	
	AddAll(arr, size, addition);
	
	printf("Test for AddAll function started:\n");
	if (*(int*)&arr[0].val != 113){printf("Wrong int addition\n");}
	if (*(int*)&arr[1].val != 224){printf("Wrong int addition\n");}
	if (*(int*)&arr[2].val != 335){printf("Wrong int addition\n");}
	if (!(IS_F_EQUALES(*(float*)&arr[3].val ,446.444))){printf("Wrong float addition\n");}
	if (!(IS_F_EQUALES(*(float*)&arr[4].val ,557.555))){printf("Wrong float addition\n");}
	if ((strcmp((char*)arr[5].val,"aaa2")!=0)){printf("Wrong string addition\n");}
	if ((strcmp((char*)arr[6].val,"bbb2")!=0)){printf("Wrong string addition\n");}
	if ((strcmp((char*)arr[7].val,"ccc2")!=0)){printf("Wrong string addition\n");}
	if ((strcmp((char*)arr[8].val,"ddd2")!=0)){printf("Wrong string addition\n");}
	if ((strcmp((char*)arr[9].val,"eee2")!=0)){printf("Wrong string addition\n");}
	printf("Test for AddAll function ended with above errors\n");
	
	DeleteAll(arr, size);

	
}

void TestPrint()
{
	size_t size, k;
	int addition;
	elem_t arr[10];
	size = 10;
	addition = 2;
	
	InitInt(111, arr);
	InitInt(222, arr + 1);
	InitInt(333, arr + 2);
	InitFloat(444.444, arr + 3);
	InitFloat(555.555, arr + 4);
	InitString("aaa", arr + 5);
	InitString("bbb", arr + 6);
	InitString("ccc", arr + 7);
	InitString("ddd", arr + 8);
	InitString("eee", arr + 9);
	
	
	printf("Test for individual Print function started:\n");
	for (k = 0; k < size; ++k)
	{
		(arr + k)->funcs->Print(arr + k);
	}
	printf("Test for individual Print function ended with above errors:\n");
	
	DeleteAll(arr, size);

	
}

void TestPrintAll()
{
	size_t size, k;
	int addition;
	elem_t arr[10];
	size = 10;
	addition = 2;
	
	InitInt(111, arr);
	InitInt(222, arr + 1);
	InitInt(333, arr + 2);
	InitFloat(444.444, arr + 3);
	InitFloat(555.555, arr + 4);
	InitString("aaa", arr + 5);
	InitString("bbb", arr + 6);
	InitString("ccc", arr + 7);
	InitString("ddd", arr + 8);
	InitString("eee", arr + 9);
	
	
	printf("Test for individual PrintAll function started:\n");
	PrintAll(arr,size);
	printf("Test for individual PrintAll function ended with above errors:\n");
	
	DeleteAll(arr, size);
	
}

void TestMax2()
{
	size_t k,j;
	int ints[5] = {1,2,3,4,5};
	float floats[5] = {1.1,2.2, 3.3, 4.4, 5.5};
	
	printf("Test for individual PrintAll function started:\n");
	for (k = 0; k < 5; ++k)
	{
		for (j = 0; j < 5; ++j)
		{
			printf("%d and %d return %d\n",ints[k], ints[j], *(int*)Max2( &ints[k], &ints[j] ) );
		}
	}
	printf("Test for individual PrintAll function ended with above errors:\n");
	
}

int main()
{

	TestAdd();
	TestAddAll();
	TestPrint();
	TestPrintAll();
	
	
	
	return 1;	
}