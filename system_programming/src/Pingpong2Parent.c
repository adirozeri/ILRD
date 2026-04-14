#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>

volatile int g_parent;

#define TRUE 1
#define FALSE 0

static void WhatParentSends()
{
    g_parent = TRUE;
}

int main()
{
    pid_t pid;
    struct sigaction sa1;
    size_t i = 0;
    g_parent = FALSE;

    memset(&sa1, 0, sizeof(sa1));
    sa1.sa_handler = WhatParentSends;
    sigemptyset(&sa1.sa_mask);
    sa1.sa_flags = 0;
    if (0 != sigaction(SIGUSR1, &sa1, NULL))
    {
        perror("sigaction1");
        exit(0);
    }

    pid = fork();
    if (pid < 0)
    {
        printf("failed to fork");
        exit(0);
    }
    
    else if (0 == pid)
    {
        /* forked proccess */
        if (-1 == execl("bin/pingpong2child", "pingpong2child", NULL))
        {
            printf("exec failed\n");
            exit(1);
        }
    }

    while (i < 10)
    {
        while (g_parent == FALSE);
        g_parent = FALSE;
        printf("%ld some signal has arrived to parent\n", i);
        kill(pid, SIGUSR2);
        ++i;
    }
    wait(NULL);

    exit(1);
    
    
}
