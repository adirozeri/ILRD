#include "ProducersConsumers.h"

#define TEST_START(test_name) \
    printf("\033[48;5;13m" "Started " #test_name " \n" "\033[0m")

#define TEST_RESULT(test_name, failed_count) \
    printf((failed_count) ? "\033[48;5;1m" "Num of " #test_name " cases failed: %ld\n" "\033[0m" : \
                            "\033[48;5;2m" "All " #test_name " Tests Passed!\n" "\033[0m", (failed_count))


int main()
{
    /*
    Exercise1(); 
    Exercise2();
    Exercise3();
    Exercise4();
    Exercise5();
    Exercise6();
    */


    return 0;
}