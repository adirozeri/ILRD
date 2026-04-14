#define _POSIX_C_SOURCE 199309L

#include <unistd.h> /* sleep */
#include <stdio.h>
#include <time.h>
#include <pthread.h>
#include <errno.h>
#include <time.h>

#include "Watchdog.h"
void uninterrupted_sleep(unsigned int seconds);



int main(int argc, char *envp[])
{
    printf("startin user\n");
    WatchdogStart(envp, 1, 2);
    
    uninterrupted_sleep(10000);
    printf("DoneSffleeping\n");
    fflush(stdout);

    WatchdogStop();
    printf("Stopped\n");

    (void) argc;
    return 0;
}

void uninterrupted_sleep(unsigned int seconds) {
    struct timespec req, rem;
    req.tv_sec = seconds;
    req.tv_nsec = 0;

    while (nanosleep(&req, &rem) == -1) {
        if (errno == EINTR) {
            req = rem;
        } else {
            perror("nanosleep error");
            break;
        }
    }
}