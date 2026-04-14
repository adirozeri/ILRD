#include <stdlib.h>
#include <stdio.h>
#include "ThreadSort.h"
int main(int argc, char* argv[])
{
    char* sorted;
    size_t num_threads = 0;
    
    if (argc > 1)
    {
        num_threads = atoi(argv[1]);
        CountingSort(&sorted, num_threads, 2000);
        
    }
    
    
    return 0;
}
