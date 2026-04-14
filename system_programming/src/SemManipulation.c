/******************************************************************************
File: SemManipulation.c
Name: Adir Ozeri
Date: 23-12-2025
Reviewer: Chaya
******************************************************************************/
#include <assert.h> /* assert */

#include <string.h> /* strtok strlen  */
#include <stdlib.h> /* malloc exit strtol atexit*/

#include <sys/sem.h> /* semget */
#include <stdio.h> /* printf stderr fprintf stdin*/
#include <semaphore.h> /* sem_post sem_getvalue sem_open sem_t sem_wait SEM_WAIT*/
#include <fcntl.h> /* For O_* constants */


#include "SemManipulation.h"

#define SUCCESS 0
#define FAILURE 1

#define CREATION_FAILURE -1

#define TRUE 1
#define FALSE 0

#define FILE_LOCATION "/home/adir/git/system_programming/test/sen_file"

#define WRONG_INPUT 0
#define EXIT 1
#define VIEW 2
#define DECREMENT 3
#define INCREMENT 4
#define EXIT_DECREMENT 5
#define EXIT_INCREMENT 6

#define HANDLERS_COUNT 7

#define MAX(a,b) (((a) < (b)) ? (b) : (a))
#define ABS(x) (((x) <= 0) ? (-(x)) : (x))

#define CHECK_PTHREAD(func_call) \
    do { \
        int ret = (func_call); \
        if (0 != ret) \
        { \
            fprintf(stderr, "Error in %s: %d\n", #func_call, ret); \
            exit(EXIT_FAILURE); \
        } \
    } while (0)


    
typedef struct Request
{
    int operation;
    long sem_value;
    int is_undo;
} request_t;

static void HandleWrongValue(long sem_value, int has_undo);
static void HandleDecrement(long sem_value, int has_undo);
static void HandleIncrement(long sem_value, int has_undo);
static void HandleExitDecrement(long sem_value, int has_undo);
static void HandleExitIncrement(long sem_value, int has_undo);
static void HandleView(long sem_value, int has_undo);
static void HandleExit(long sem_value, int has_undo);

sem_t* sem;
int undo_val;
typedef void (*command_handler_t)(long number, int has_undo);
command_handler_t g_command_table[HANDLERS_COUNT];

void RemoveNewline(char* text)
{
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n')
    {
        text[len - 1] = '\0';
    }
}

void GetInputFromUser(char* question, char* respond)
{
    printf("%s", question);
    fgets(respond, 100, stdin);
    RemoveNewline(respond);
}

int SemWait(sem_t* sem, size_t n)
{
    size_t count = 0;
    for (count = 0; count < n; ++count)
    {
        CHECK_PTHREAD(sem_wait(sem));
    }
    return count;
}

static void InitializeLut()
{
    g_command_table[WRONG_INPUT] = HandleWrongValue;
    g_command_table[EXIT] = HandleExit;
    g_command_table[VIEW] = HandleView;
    g_command_table[DECREMENT] = HandleDecrement;
    g_command_table[INCREMENT] = HandleIncrement;
    g_command_table[EXIT_DECREMENT] = HandleExitDecrement;
    g_command_table[EXIT_INCREMENT] = HandleExitIncrement;
    

}

int ParseRespond(char* respond, request_t* req)
{
    const char* del = " ";
    char* token = NULL;

    assert(respond);
    assert(req);


    while (*respond == ' ')
    {
        ++respond;
    }
    
    if (strlen(respond) == 0)
    {
        req->operation = WRONG_INPUT;
        return SUCCESS;
    }

    token = strtok(respond, del);
    if(strlen(token) > 1)
    {
        req->operation = WRONG_INPUT;
        return SUCCESS;
    }

    switch (token[0])
    {
        case 'D':
            req->operation = DECREMENT;
            
            if ((token = strtok(NULL, del)) == NULL)
            {
                return FAILURE;
            }
            req->sem_value = strtol(token,NULL,10);

            token = strtok(NULL, del);
            if (token != NULL)
            {
                req->is_undo = !strcmp(token, "undo");
            }
            return SUCCESS;

        case 'I':
            req->operation = INCREMENT;
            
            if ((token = strtok(NULL, del)) == NULL)
            {
                return FAILURE;
            }
            req->sem_value = strtol(token,NULL,10);

            token = strtok(NULL, del);
            if (token != NULL)
            {
                req->is_undo = !strcmp(token, "undo");
            }
            return SUCCESS;

        case 'V':
            req->operation = VIEW;
            return SUCCESS;

        case 'X':
            req->operation = EXIT;
            return SUCCESS;

        default:
            req->operation = WRONG_INPUT;
            return SUCCESS;
    }
}

void InitReq(request_t* req)
{
    assert(req);

    req->operation = -1;
    req->sem_value = 0;
    req->is_undo = 0;
}

static void HandleWrongValue(long sem_value, int has_undo)
{
    (void)sem_value;
    (void)has_undo;
    printf("Wrong input, try again.\n");
    return;
}

static void HandleDecrement(long sem_value, int has_undo)
{
    while (sem_value > 0)
    {
        CHECK_PTHREAD(sem_wait(sem));
        --sem_value;
        undo_val -= has_undo;
    }
    return;
}

static void HandleIncrement(long sem_value, int has_undo)
{
    while (sem_value > 0)
    {
        CHECK_PTHREAD(sem_post(sem));
        --sem_value;
        undo_val += has_undo;
    }
    return;
}

static void HandleExitDecrement(long sem_value, int has_undo)
{
    (void)has_undo;
    while (sem_value > 0)
    {
        CHECK_PTHREAD(sem_trywait(sem));
        --sem_value;
    }
    return;
}

static void HandleExitIncrement(long sem_value, int has_undo)
{
    (void)has_undo;
    while (sem_value > 0)
    {
        CHECK_PTHREAD(sem_post(sem));
        --sem_value;
    }
    return;
}
static void HandleView(long sem_value, int has_undo)
{
    int value;
    (void)sem_value;
    (void)has_undo;
    
    CHECK_PTHREAD(sem_getvalue(sem, &value));
    printf("Semaphore value: %d\n", value);
    
    return;
}

static void ExitSignlHandler()
{
    g_command_table[EXIT](0, 0);
}

static void HandleExit(long sem_value, int has_undo)
{
    int operation = undo_val < 0 ? EXIT_INCREMENT : EXIT_DECREMENT;

    (void)sem_value;
    (void)has_undo;
    
    g_command_table[operation](ABS(undo_val), 0);

    CHECK_PTHREAD(sem_close(sem));

    return;
}

int SemManipulation(const char* name)
{
    char respond[100] = {'\0'};
    request_t req = {0,0,0};
    undo_val = 0;
    
    atexit(ExitSignlHandler);

    InitializeLut();
    if ((sem = sem_open(name, O_CREAT, 0644, 0)) == SEM_FAILED)
    {
        printf("sem_open failed\n");
        return FAILURE;
    }
    
    InitReq(&req);
    while (req.operation != EXIT)
    {
        InitReq(&req);
        GetInputFromUser("What action to do >> ", respond);
        ParseRespond(respond, &req);
        if (req.operation == EXIT)
        {
            break;
        }

        g_command_table[req.operation](req.sem_value, req.is_undo);
    }

    return 0;
}