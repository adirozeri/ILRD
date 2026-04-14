#include <string.h>
#include "Structs.h"

#define MAX2(a, b) ((a) > (b)) ? (a) : (b)
#define MAX3(a, b, c) MAX2(MAX2(a, b), c)

int AddInt(elem_t* element, int num)
{
	if (NULL == element)
    {
        return 1;
    }
	
	*(int*)&element->val  += num;
	
	return 0;
}

int AddFloat(elem_t* element, int num)
{
	if (NULL == element)
    {
        return 1;
    }
	
	*(float*)&element->val += num;
	
	return 0;
}

int AddString(elem_t* element, int num)
{
	char* new_str;
	size_t new_size;
	char num_str[30];
	
	if (NULL == element || NULL == element->val)
    {
        return 1;
    }
	
	Itoa(num, num_str, 10);
	
	new_size = strlen((char*)element->val) + strlen(num_str);
	
	new_str = (char*)realloc((char*)element->val,new_size+1);
	if (NULL == new_str)
	{
		return 1;
	}

	element->val = new_str;
    strcat((char*)element->val, num_str);
	
	return 0;
}

void PrintInt(const elem_t* element)
{
	if (NULL == element)
    {
        return;
    }
	printf("%d\n", *(int*)&element->val);
}

void PrintFloat(const elem_t* element)
{
	if (NULL == element)
    {
        return;
    }
	printf("%f\n", *(float*)&element->val);
}

void PrintString(const elem_t* element)
{
	if (NULL == element || NULL == element->val)
    {
        return;
    }
	printf("%s\n", (char*)element->val);
}

void DeleteInt(elem_t* element)
{
	if (NULL == element)
    {
        return;
    }
	element->val = NULL;
	element->funcs = NULL;
}

void DeleteFloat(elem_t* element)
{
	if (NULL == element)
    {
        return;
    }
	element->val = NULL;
	element->funcs = NULL;
}

void DeleteString(elem_t* element)
{
	free(element->val);
	element->val = NULL;
	element->funcs = NULL;
}

static elem_func_t int_funcs = {AddInt, PrintInt, DeleteInt};
static elem_func_t float_funcs = {AddFloat, PrintFloat, DeleteFloat};
static elem_func_t string_funcs = {AddString, PrintString, DeleteString};

int InitInt(int val, elem_t* element)
{
	if (NULL == element)
    {
        return 1;
    }
	
	*(int*)&element->val = val;
	element->funcs = &int_funcs;
	
	return 0;
}

int InitFloat(float val, elem_t* element)
{
	if (NULL == element)
    {
        return 1;
    }
	*(float*)&element->val = val;

	element->funcs = &float_funcs;
	
	return 0;
}

/*Recieves a pointer to data on the heap*/
int InitString(const char* val, elem_t* element)
{
	size_t size;
	
	if (NULL == element || NULL == val)
    {
        return 1;
    }
	
	size = strlen(val) + 1;
	element->val = (char*)malloc(size );
	if (NULL == element->val)
	{
		return 1;
	}
	strcpy((char*)element->val,val);
	element->funcs = &string_funcs;
	return 0;
}

void PrintAll(const elem_t* arr, size_t size)
{
	size_t k=0;
	
	if (NULL == arr)
    {
        return;
    }
	
	for (k = 0; k < size; ++k)
    {
        if (NULL != arr[k].funcs && NULL != arr[k].funcs->Print)
        {
            arr[k].funcs->Print(&arr[k]);
        }
    }
}

int AddAll(elem_t* arr, size_t size, int addition)
{
	size_t k;
	
	if (NULL == arr)
    {
        return 1;
    }
	
	for (k = 0; k < size; ++k)
    {
        if (NULL != arr[k].funcs && NULL != arr[k].funcs->Add)
        {
            if (0 != arr[k].funcs->Add(&arr[k], addition))
            {
                return 1;
            }
        }
    }
	
	return 0;
}

int DeleteAll(elem_t* arr, size_t size)
{
	size_t k;
    
    if (NULL == arr)
    {
        return 1;
    }
    
    for (k = 0; k < size; ++k)
    {
        if (NULL != arr[k].funcs && NULL != arr[k].funcs->Delete)
        {
            arr[k].funcs->Delete(&arr[k]);
        }
    }
	
	return 0;
} 

