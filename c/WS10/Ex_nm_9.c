#include <stdio.h>

union numbers
{
    int i;
    float f;
    double d;
};

struct X
{
    int i;
    char c;
    double d;
    short s;
};

struct card
{
    unsigned int suit : 2;
    unsigned int face_value : 4;
};

int main(void)
{
    printf("sizeof(union numbers) = %lu bytes\n", 
           (unsigned long)sizeof(union numbers));
    
    printf("sizeof(struct X) = %lu bytes\n", 
           (unsigned long)sizeof(struct X));
    
    printf("sizeof(struct card) = %lu bytes\n", 
           (unsigned long)sizeof(struct card));

    return 0;
}