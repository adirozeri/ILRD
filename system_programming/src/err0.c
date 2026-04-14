#include <stdio.h>
int main()
{
    size_t i = 0;
    while (i < 5)
    {
        sleep(2);
        printf("from file error is 0 %d\n", i);
        ++i;
    }
return 0;
}