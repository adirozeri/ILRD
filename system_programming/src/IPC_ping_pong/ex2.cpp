#include <sys/wait.h>
#include <iostream>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>


int main()
{
    int pong_fd[2];
    int ping_fd[2];
    char buffer_in[100] = {0};

    if (-1 == pipe(pong_fd))
    {
        std::cout << "pipe failed" << std::endl;
        return 1;
    }

    if (-1 == pipe(ping_fd))
    {
        std::cout << "pipe failed" << std::endl;
        return 1;
    }

    pid_t pid = fork();
    if (-1 == pid)
    {
        std::cout << "fork failed" << std::endl;
        return 1;
    }

    if (pid == 0)// child process
    {
        close(pong_fd[0]);
        close(ping_fd[1]);

        char buffer_out[] = "ping";
                
        if (-1 == write(pong_fd[1], buffer_out, strlen(buffer_out)))
        {
            std::cout << "write failed" << std::endl;
        }
        
        if (-1 == read( ping_fd[0], buffer_in, sizeof(buffer_out)))
        {
            std::cout << "read failed" << std::endl;
        }

        std::cout << buffer_in << std::endl;      

        close(pong_fd[1]);
        close(ping_fd[0]);
        _exit(0);
    }
    else // parent process
    {
        close(pong_fd[1]);
        close(ping_fd[0]);

        char buffer_out[] = "pong";

        if (-1 == write(ping_fd[1], buffer_out, strlen(buffer_out)))
        {
            std::cout << "write failed" << std::endl;
        }

        if (-1 == read( pong_fd[0], buffer_in, sizeof(buffer_out)))
        {
            std::cout << "read failed" << std::endl;
        }

        std::cout << buffer_in << std::endl;
        
        close(pong_fd[0]);
        close(ping_fd[1]);
        wait(NULL);
    }

    
    return 0;
}