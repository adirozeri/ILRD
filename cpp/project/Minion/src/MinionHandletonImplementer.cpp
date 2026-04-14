#define I_AM_THE_HANDLETON_IMPLEMENTER
#include "Handleton.hpp"

#include "Factory.hpp"
#include "AMessageHeader.hpp"
// #include "Logger.hpp"
namespace ilrd
{
typedef Factory<AMessageHeader, int> MessageFactory;
INSTANTIATE_HANDLETON(MessageFactory);
// INSTANTIATE_HANDLETON(Logger);

}
    



/* 

    g++ -fPIC -shared \
    -I./include \
    -I./project/Utils/include \
    -I./project/Framework/include \
    -I./project/Master/include \
    -o libminionhandleton.so \
    project/Minion/src/MinionHandletonImplementer.cpp
*/


/* 
g++ -std=c++23 -g -I./include -I./project/Utils/include -I./project/Framework/include -I./project/Minion/include -I./project/Master/include project/Minion/test/RunMinion.cpp project/Framework/src/FrameWorkTask.cpp project/Framework/src/InputMediator.cpp project/Framework/src/Framework.cpp project/Minion/src/MinionCommands.cpp project/Minion/src/MasterProxy.cpp src/Logger.cpp src/ThreadPool.cpp src/LinuxFdListener.cpp src/AsyncInjection.cpp src/Reactor.cpp src/Scheduler.cpp libminionhandleton.a -ldl -o full_project_minion_exe

g++ -c \
-I./include \
-I./project/Utils/include \
-I./project/Framework/include \
-I./project/Master/include \
-o minionhandleton.o \
project/Minion/src/MinionHandletonImplementer.cpp

ar rcs libminionhandleton.a minionhandleton.o
*/
/* 

alias fmin1='./full_project_minion_exe 1'
alias fmin2='./full_project_minion_exe 2'
alias fmin3='./full_project_minion_exe 3'


 */