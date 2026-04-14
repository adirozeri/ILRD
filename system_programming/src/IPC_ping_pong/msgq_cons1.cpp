#include <sys/stat.h>
#include <iostream>
#include <fcntl.h>
#include <mqueue.h>
#include <string.h>
#include <unistd.h>

#include "MsgQueue.hpp"
int main()
{
    MQueue mq("/myqueue1");

    char buffer[MSG_SIZE] = {0};
    mq.Read(buffer, MSG_SIZE, NULL);
    std::cout << buffer << std::endl;

}