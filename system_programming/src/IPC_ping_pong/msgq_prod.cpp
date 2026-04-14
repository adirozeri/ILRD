#include <sys/stat.h>
#include <iostream>
#include <fcntl.h>
#include <mqueue.h>
#include <string.h>
#include <unistd.h>

#include "MsgQueue.hpp"

int main()
{
    std::cout << "start" << std::endl;
    MQueue mq("/myqueue1");
    
    char buffer_in_1[] = "msg1";
    char buffer_in_2[] = "msg2";
    char buffer_in_3[] = "msg3";
    char buffer_in_4[] = "msg4";
    char buffer_in_5[] = "msg5";
    
    
    mq.Write(buffer_in_1, strlen(buffer_in_1), 1);
    mq.Write(buffer_in_2, strlen(buffer_in_2), 2);
    mq.Write(buffer_in_3, strlen(buffer_in_3), 2);
    mq.Write(buffer_in_4, strlen(buffer_in_4), 4);
    mq.Write(buffer_in_5, strlen(buffer_in_5), 5);

}