

#include <sys/stat.h>
#include <iostream>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>


class NamedPipe
{
public:
    NamedPipe(const char* pipename) : name(StrDup(pipename))
    {
        mkfifo(name, 0644);
    }
    ~NamedPipe() throw()
    {
        unlink(name);
        delete[] name;
    }

    void Write(const char* data)
    {
        int fd = open(name, O_WRONLY);
        if (-1 == fd)
        {
            std::cout << "open failed" << std::endl;
            return;
        }
        if (-1 == write(fd, data, strlen(data)))
        {       
            std::cout << "write failed" << std::endl;
        }
        close(fd);
    }

    void Read(char* buffer)
    {
        int fd = open(name, O_RDONLY);
        if (-1 == fd)
        {
            std::cout << "open failed" << std::endl;
            return;
        }
        if (-1 == read(fd, buffer, sizeof(buffer)))
        {
            std::cout << "read failed" << std::endl;
        }
        
        close(fd);
    }

private:
    char* StrDup(const char* str)
    {
        size_t len = strlen(str) + 1;
        char* tmp = new char[len];
        strncpy(tmp, str, len);
        return tmp;
    }

    const char* name;
};

int main()
{
    NamedPipe pipe_pong("/tmp/pong");
    NamedPipe pipe_ping("/tmp/ping");

    
    char buffer_in[10] = {0};
    pipe_ping.Read(buffer_in);
    
    char buffer_out[] = "pong";
    pipe_pong.Write(buffer_out);

    std::cout << buffer_in << std::endl;


}