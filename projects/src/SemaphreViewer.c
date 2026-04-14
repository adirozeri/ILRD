#include <stdio.h>
#include <semaphore.h>
#include <fcntl.h> /* For O_* constants */

static char* name_sem_thread = "sem_thread";
static char* name_sem_proc = "sem_proc";
static sem_t* sem_thread;
static sem_t* sem_proc;

int main()
{
    int value = 0;

    if ((sem_thread = sem_open(name_sem_thread, O_CREAT, 0644, 0)) == SEM_FAILED)
    {
        printf("sem1_open failed\n");
        return 1;
    }

    if ((sem_proc = sem_open(name_sem_proc, O_CREAT, 0644, 0)) == SEM_FAILED)
    {
        printf("sem2_open failed\n");
        return 1;
    }

    sem_getvalue(sem_thread, &value);
    printf("sem_thread value: %d\n", value);

    sem_getvalue(sem_proc, &value);
    printf("sem_thread value: %d\n", value);

    return 0;
}
