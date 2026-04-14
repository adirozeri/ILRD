#include <sys/stat.h>
#include <iostream>
#include <fcntl.h>
#include <mqueue.h>
#include <string.h>
#include <unistd.h>

#include "ex5.hpp"
int main()
{
    SharedMem myshm("/shmpath11");
    char buffer[100] = {0};
    myshm.ShowMsgCount();
    myshm.Read(buffer,0);
    std::cout << buffer << std::endl;
}