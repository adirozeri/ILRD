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
    
    myshm.Write("11111");
    myshm.Write("22222");
    myshm.Write("33333");
    myshm.ShowMsgCount();


}