#define _POSIX_C_SOURCE 200112L /* struct sigaction */
#include <stdlib.h>  /* malloc exit strtol atexit */
#include <sys/wait.h>  /* waitpid */
#include <assert.h> /* assert */
#include <stdio.h> /* printf stderr fprintf stdin*/
#include <semaphore.h> /* sem_post sem_getvalue sem_open sem_t sem_wait SEM_WAIT*/
#include <fcntl.h> /* For O_* constants */
#include <signal.h>/* siginfo_t SIGUSR1  struct sigaction*/
#include <pthread.h>
#include <unistd.h> /* getpid */
#include <semaphore.h>
#include <string.h> /* strcpy */

#include "Scheduler.h"
#include "Watchdog_internal.h"

#ifdef DEBUG
    #define LOG(msg) printf(msg)
#else
    #define LOG(msg) fprintf(stderr, msg)
#endif

#define GREEN_BG "\033[42m"
#define RESET "\033[0m"
#define RED_BG "\033[41m"
#define TOTAL_INTERNAL_ARGS 6


    
volatile sig_atomic_t alive_g = 1;

static void ParseArgs(int argc, char* argv[]);
static void HandlerSIGUSR2(int sig);
static void InitializeHandlers();
static int WdCheck(void* param);

int main(int argc, char* argv[], char* envp[])
{
    (void)envp;
    if (argc == 1)
    {
        LOG("Watchdog is not standalone\n");

        return 1;
    }
    atexit(AtExitCleanup);
    ParseArgs(argc, argv);
    SetSemaphores();

    InitializeHandlers();
    InitializeScheduler(WdCheck);
    SemPostSafe(g_params.sem_proc);
    SemWaitSafe(g_params.sem_thread);
    if(0 != SchedulerRun(g_params.sched))
    {
        printf("WD Failed to run Scheduler\n");
    }

    free(g_params.new_args);
    g_params.new_args = NULL;
    return 0;
}

static void ParseArgs(int argc, char* argv[])
{
    size_t original_count = 0;
    size_t i = 0;
    
    g_params.param.pid       = strtol(argv[1], NULL, 10);
    g_params.param.tolerance = strtol(argv[2], NULL, 10);
    g_params.param.interval  = strtol(argv[3], NULL, 10);
    
    strncpy(g_params.name_sem_thread, argv[4], 31);
    g_params.name_sem_thread[31] = '\0';
    
    strncpy(g_params.name_sem_proc, argv[5], 31);
    g_params.name_sem_proc[31] = '\0';
    
    original_count = argc - TOTAL_INTERNAL_ARGS;

    g_params.new_args = malloc((original_count + 1) * sizeof(char*));
    if (NULL == g_params.new_args)
    {
        LOG("Memory allocation failed: new_args in ParseArgs\n");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < original_count; ++i)
    {
        g_params.new_args[i] = argv[i + TOTAL_INTERNAL_ARGS];
    }
    g_params.new_args[original_count] = NULL;
}

static void HandlerSIGUSR2(int sig)
{
    (void)sig;
    exit(0);
}

static void InitializeHandlers()
{
    struct sigaction sa_sig1;
    struct sigaction sa_sig2;
    sa_sig1.sa_handler = HandlerSend;
    sigemptyset(&sa_sig1.sa_mask);
    sa_sig1.sa_flags = 0;
    if (0 != sigaction(SIGUSR1, &sa_sig1, NULL))
    {
        LOG("sigaction failed.\n");
        exit(EXIT_FAILURE);
    }

    sa_sig2.sa_handler = HandlerSIGUSR2;
    sigemptyset(&sa_sig2.sa_mask);
    sa_sig2.sa_flags = 0;
    if (0 != sigaction(SIGUSR2, &sa_sig2, NULL))
    {
        LOG("sigaction failed.\n");
        exit(EXIT_FAILURE);
    }
}

static int WdCheck(void* param)
{
    (void)param;

    if (alive_g <= (int)(g_params.param.tolerance))
    {
        ++alive_g;
        /* LOG(GREEN_BG"WD:"RESET RED_BG"no signal from process." RESET "\n"); */
    }
    else
    {
        AtExitCleanup();
        kill(g_params.param.pid, SIGKILL);
        waitpid(g_params.param.pid, NULL, WUNTRACED);
        /*
        LOG("WD: Waiting 1 second before restarting User Process...\n");
        sleep(1);
        */
       
        if (-1 == execv(g_params.new_args[0], g_params.new_args))
        {
            LOG("exec failed\n");
            _exit(EXIT_FAILURE);
        }
    }

    return 1;
}
