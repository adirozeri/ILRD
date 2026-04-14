/* 
adir@adirlaptop:~/git/system_programming$ gcc src/Pingpong1.c -o bin/pingpong1
adir@adirlaptop:~/git/system_programming$ bin/pingpong1
*/
#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>

volatile int g_child;
volatile int g_parent;

#define TRUE 1
#define FALSE 0

static void WhatChildSends()
{
    g_child = TRUE;
}

static void WhatParentSends()
{
    g_parent = TRUE;
}

int main()
{
    pid_t pid;
    struct sigaction sa1;
    struct sigaction sa2;
    size_t i = 0;
    
    g_child = FALSE;
    g_parent = TRUE;

    memset(&sa1, 0, sizeof(sa1));
    sa1.sa_handler = WhatParentSends;
    sigemptyset(&sa1.sa_mask);
    sa1.sa_flags = 0;
    if (0 != sigaction(SIGUSR1, &sa1, NULL))
    {
        perror("sigaction1");
        exit(0);
    }
    
    memset(&sa2, 0, sizeof(sa2));
    sa2.sa_handler = WhatChildSends;
    sigemptyset(&sa2.sa_mask);
    sa2.sa_flags = 0;
    
    if (0 != sigaction(SIGUSR2, &sa2, NULL))
    {
        perror("sigaction2");
        exit(0);
    }

    pid = fork();
    if (pid < 0)
    {
        printf("failed to fork");
        exit(0);
    }
    if (0 == pid)
    {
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
    else
    {
        /* parent */
        while (i < 10)
        {
            while (g_parent == FALSE);
            g_parent = FALSE;
            printf("%ld some signal has arrived to parent\n", i);
            kill(pid, SIGUSR2);
            ++i;
        }
        wait(NULL);
    }
    
}
