/* gcc src/Pingpong2Child.c  -o bin/pingpong2child; gcc src/Pingpong2Parent.c -o bin/pingpong2parent; bin/pingpong2parent */
#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>

volatile int g_child;

#define TRUE 1
#define FALSE 0

static void WhatChildSends()
{
    g_child = TRUE;
}

int main()
{
    struct sigaction sa2;
    size_t i = 0;
    
    g_child = TRUE;
    
    memset(&sa2, 0, sizeof(sa2));
    sa2.sa_handler = WhatChildSends;
    sigemptyset(&sa2.sa_mask);
    sa2.sa_flags = 0;
    
    if (0 != sigaction(SIGUSR2, &sa2, NULL))
    {
        perror("sigaction2");
        exit(0);
    }

    while (i < 10)
    {
        while (g_child == FALSE);
        g_child = FALSE;
        printf("%ld some signal has arrived to child\n", i);
        kill(getppid(), SIGUSR1);
        ++i;
    }
    exit(0);
    

}
