#include <string.h> /* strcat()  */
#include <stdio.h> /* printf() */

#include "SemManipulation.h"

#define RESET_BUFFER(buffer) memset((buffer), 0, sizeof((buffer)));
#define INT_READ_FROM_BUFFER(b) *(int*)(&(b))

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))

int main(int argc, char *argv[]) 
{
    if (argc < 2)
    {
        printf("Missing semaphore name, please run again. in the format \"\\sem_name\"\n");
        return 1;
    }

    printf("Recieved semaphore name: %s\n", argv[1]);
    SemManipulation(argv[1]);
    
    return 0;
}
/* 
clear; gd -Iinclude test/SemManipulationTest.c  src/SemManipulation.c -o bin/semmanip; bin/semmanip "sem"
*/