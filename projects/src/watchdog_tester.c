#define _POSIX_C_SOURCE 200112L /* struct sigaction */
#define RED_BG "\033[41m"
#define RESET "\033[0m"
#include <time.h>
#include <stdio.h>      /* popen pclose fgets printf sprintf */
#include <stdlib.h>     /* strtol EXIT_FAILURE */
#include <assert.h>     /* assert */
#include <sys/types.h>  /* pid_t */
#include <sys/wait.h>   /* waitpid */
#include <signal.h>     /* kill SIGTERM sigaction SIGCHLD SIG_IGN */
#include <unistd.h>     /* fork execv execl _exit sleep */
#include <fcntl.h>      /* open O_WRONLY */

#define TOLERANCE 3
#define TOTAL_TESTS 500

/* name of the user executable try to keep it less than 15 letters*/
#define USER_IDENTIFIER "wd_user_proc_te"

/* name of the wd executable try to keep it less than 15 letters*/
#define WD_IDENTIFIER "wd_exe_d"

/* keep watchdoe exe and user exe in the same directory */
#define USER_PROCESS_PATH "/home/adir/git/wd_user_proc_test"

/* library path where the *.so */
#define LIB_PATH "/home/adir/git/projects/bin/debug/user_proc"

void PreventZombies(void)
{
    struct sigaction sa;
    
    sa.sa_handler = SIG_IGN;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_NOCLDWAIT;
    
    sigaction(SIGCHLD, &sa, NULL);
}

pid_t GetProcessPidByName(const char* process_name)
{
    FILE* fp;
    char command[256];
    char buffer[32];
    pid_t pid = 0;
    char* endptr;
    int status = -1;
    int try = 0;
    
    assert(NULL != process_name);
    sprintf(command, "pgrep %s", process_name);
    
    while (status != 0 && try < TOLERANCE)
    {
        ++try;
        fp = popen(command, "r");
        if (NULL != fp)
        {
            if (fgets(buffer, sizeof(buffer), fp) != NULL)
            {
                pid = (pid_t)strtol(buffer, &endptr, 10);
                if (endptr != buffer && pid != 0)
                {
                    status = 0;
                }
            }
            pclose(fp);
        }
        
        if (status != 0) {
            sleep(1);
        }
    }
    return pid;
}

pid_t RunUserProc(void)
{
    pid_t pid;
    int devnull;
    char* user_proc_path = USER_PROCESS_PATH;
    
    char* ld_lib_path = LIB_PATH;
    
    pid = fork();
    if (-1 == pid)
    {
        return -1;
    }
    
    if (0 == pid)
    {
        devnull = open("/dev/null", O_RDWR);
        if (-1 != devnull)
        {
            dup2(devnull, STDIN_FILENO);   
            dup2(devnull, STDOUT_FILENO);  
            dup2(devnull, STDERR_FILENO);  
            close(devnull);
        }
        
        /* setenv("LD_LIBRARY_PATH", ld_lib_path, 1); */
        execl(user_proc_path, user_proc_path, (char*)NULL);
        _exit(EXIT_FAILURE);
    }
    
    return pid;
}

void KillWd(void)
{
    pid_t wd_pid;
    
    wd_pid = GetProcessPidByName(WD_IDENTIFIER);
    if (wd_pid > 0)
    {
        kill(wd_pid, SIGKILL);
    }
    else
    {
        printf("Watchdog process not found\n");
    }
}

void KillUser(void)
{
    pid_t user_pid;
    
    user_pid = GetProcessPidByName(USER_IDENTIFIER);
    if (user_pid > 0)
    {
        kill(user_pid, SIGKILL);
    }
    else
    {
        printf("User process not found\n");
    }
}

void KillBoth(void)
{
    KillUser();
    KillWd();
}

void SleepWithCountdown(unsigned int seconds)
{
    unsigned int remaining = 0;
    
    remaining = seconds;
    
    while (remaining > 1)
    {
        printf("Time remaining: %d\\%u seconds\r",seconds, remaining);
        fflush(stdout);
        sleep(1);
        remaining--;
    }
    printf("Time remaining: %d\\%u seconds - ",seconds, remaining);
    
}

void CheckIfBothAlive(void)
{
    pid_t user_pid = 0;
    pid_t wd_pid = 0;

    user_pid = GetProcessPidByName(USER_IDENTIFIER);
    wd_pid = GetProcessPidByName(WD_IDENTIFIER);

    if (user_pid == 0)
    {
        printf(RED_BG"User process did not recover"RESET"\n");
    }
    if(wd_pid == 0)
    {
        printf(RED_BG"WD process did not recover"RESET"\n");
    }

}

int main(void)
{
    char* user_proc_exe_path = USER_PROCESS_PATH;
    char* args[] = {user_proc_exe_path, NULL};
    pid_t user_pid = 0;
    pid_t wd_pid = 0;
    pid_t alias_pid = 0;
    int i = 0;
    int dice = 0;
    int tries = 0;
    
    PreventZombies();
    srand((unsigned int)time(NULL));
    printf("Killing both (should not find processes)\n");
    KillBoth();
    printf("Done killing both\n");
    alias_pid = RunUserProc();
    if (-1 == alias_pid)
    {
        printf("Failed to run user_proc\n");
        return 1;
    }
    printf("User Process started\n");
    
    
    CheckIfBothAlive();
    while (tries < TOTAL_TESTS)
    {
        dice = rand() % 3;
        printf("%d/%d - ", tries, TOTAL_TESTS);
        if (dice == 0)
        {
            KillUser();
            printf("WD killed\n");
        }
        else
        {
            KillWd();
            printf("User killed\n");
        }
        SleepWithCountdown(8);
        CheckIfBothAlive();
        ++tries;
    }
    KillBoth();
    printf("Both killed\n");
    
    
    return 0;
}