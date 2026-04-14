#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_LENGTH 100
int RunFork(char* command);
int RunSystem(char* command);
void RemoveNewline(char* text);
void GetInputFromUser(char* question, char* respond);

void CommandTokenizer(char* command, char* tokens[])
{
    size_t i = 0;
    char* token = NULL;

    token = strtok(command, " ");

    while (token != NULL) 
    {
        tokens[i] = token;
        token = strtok(NULL, " ");
        ++i;
    }
    tokens[i] = NULL;
}

int RunFork(char* command)
{
    int status = 0;
    pid_t pid = 0;
    char* tokens[MAX_LENGTH] = {0};
    CommandTokenizer(command, tokens);
    
    pid  = fork();
    if (-1 == pid)
    {
        return 1;
    }
    
    if (0 == pid)
    {
        if (-1 == execvp(tokens[0], tokens))
        {
            printf("exec failed");
        }
        exit(1);

    }

    if (-1 == wait(&status))
    {
        printf("wait failed");
        return 1;
    }

    if (WIFEXITED(status) && 0 != WEXITSTATUS(status))
    {
        printf("execvp: error statul val %d\n", status);
        printf("execvp: error statul val %d\n", WIFEXITED(status));
        printf("execvp: error from file %d\n", WEXITSTATUS(status));
    }

    return 0;
}

int RunSystem(char* command)
{
    int status = 0;
    
    status = system(command);
    if (-1 == status)
    {
        perror("system failed");
        return 1;
    }

    if (WIFEXITED(status) && 0 != WEXITSTATUS(status))
    {
        printf("system: error statul val %d\n", status);
        printf("system: error statul val %d\n", WIFEXITED(status));
        printf("system: error from file %d\n", WEXITSTATUS(status));

    }
    
    return 0;
}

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
    fgets(respond, MAX_LENGTH, stdin);
    RemoveNewline(respond);
    /* printf("respond is %s: \n", respond); */
}

int run(void)
{
    char command[MAX_LENGTH] = {0};
    char type[MAX_LENGTH] = {0};
    int (*func_chosen)(char* command) = NULL;
    char* t[MAX_LENGTH];

    GetInputFromUser("What type to use?\nsystem\nfork\n", type);

    if (strcmp("fork", type) == 0)
    {
        func_chosen = RunFork;
    }

    else if (strcmp("system", type) == 0)
    {
        func_chosen = RunSystem;
    }

    GetInputFromUser("What command to run?: \n", command);

    while (strcmp("exit", command) != 0)
    {
        if (0 != func_chosen(command))
        {
            printf("Command execution had issues\n");
            return 1;
        }

        GetInputFromUser("What command to run?: \n", command);
    }

    return 0;
}