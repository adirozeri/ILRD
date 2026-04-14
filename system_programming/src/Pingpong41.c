/* 
gcc src/Pingpong41.c  -o bin/pingpong41; bin/pingpong41 &
[1] 1514361
adir@adirlaptop:~/git/system_programming$ bin/pingpong41 1514361
*/
#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>

volatile int g_flag;
volatile pid_t sender_pid;

#define TRUE 1
#define FALSE 0

static void SignalHandler(int sig, siginfo_t* info, void* context)
{
    sender_pid = info->si_pid;
    g_flag = TRUE;
}

int main(int argc, char* argv[])
{
    struct sigaction sa1;
    size_t i = 0;
    
    memset(&sa1, 0, sizeof(sa1));
    sa1.sa_sigaction = SignalHandler;
    sigemptyset(&sa1.sa_mask);
    sa1.sa_flags = SA_SIGINFO;
    if (0 != sigaction(SIGUSR1, &sa1, NULL))
    {
        perror("sigaction1");
        exit(0);
    }

    if (1 < argc)
    {
        printf("this is second process");
        sender_pid = (pid_t)strtol(argv[1], NULL, 10);
        g_flag = TRUE;
    }

    while (i < 10)
    {
        while (g_flag == FALSE);
        g_flag = FALSE;
        printf("%ld signal has arrived to %d\n", i, sender_pid);
        kill(sender_pid, SIGUSR1);
        ++i;
    }

    exit(1);    
}
