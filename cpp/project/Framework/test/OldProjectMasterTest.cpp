// #include <cstdlib> /* size_t */
// #include <cstring> /* strcpy */
// #include <cassert> /*  assert  */
// #include <iostream>
#include <memory>

#include "Framework.hpp"
#include "MasterArgs.hpp"
#include "MasterCommands.hpp"

using namespace ilrd;

namespace ilrd
{
////////////////////////////////////////////
// Fron now on - test code (not generic): //
////////////////////////////////////////////

// At least one IInputProxy implementations (e.g. for terminal)


// enum Task_Types
// {
// PRINT,
//     PRINTINJECTION,
//     QUIT
// };

// At least two IKeyTask implementations (e.g. for any key, and a separate one for 'q')
// class PrintKeyArgs : public IKeyArgs 
// {
// public:
//     PrintKeyArgs(std::string str): m_str(str) {}

//     int GetKey() { return PRINT;}
    
//     std::string m_str;
// };

/* class PrintCommand : public ICommand  
{
    std::unique_ptr<WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> task)
    {
        std::shared_ptr<PrintKeyArgs> derived_task = std::dynamic_pointer_cast<PrintKeyArgs>(task);

        std::cout << "PrintCommand: " << derived_task->m_str << std::endl;

        return NULL;
    }
}; */

// class QuitKeyArgs : public IKeyArgs 
// {
//     int GetKey()
//     {
//         return QUIT;
//     }
// };

/* class QuitCommand : public ICommand
{
    std::unique_ptr<WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> task)
    {
        std::cout << "Bye" << std::endl;
        Singleton<ThreadPool>::GetInstance()->Pause();
        exit(0);
    }
};
 */
// class PrintInjectionKeyArgs : public IKeyArgs 
// {
// public:
//     PrintInjectionKeyArgs(std::string str): m_str(str) { std::cout << "created" << std::endl; }

//     int GetKey() { return PRINTINJECTION;}
    
//     std::string m_str;

// };
/* class PrintCommandInjection : public ICommand
{
public:
    PrintCommandInjection(std::function<bool()> action, std::chrono::milliseconds time_interval):
        m_action(action), m_time_interval(time_interval)
    {

    }
    std::unique_ptr<WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> task)
    {
        std::shared_ptr<PrintInjectionKeyArgs> derived_task = std::dynamic_pointer_cast<PrintInjectionKeyArgs>(task);
        
        std::cout << "InjectionCommand: " << derived_task->m_str << std::endl;
        
        return std::unique_ptr<WaitForResponseParams>(new WaitForResponseParams({m_action, m_time_interval}));
    }
private:
    std::function<bool()> m_action;
    std::chrono::milliseconds m_time_interval;
}; */


/* std::shared_ptr<ICommand> CreateCommandPrint()
{
    return std::make_shared<PrintCommand>();
}

std::shared_ptr<ICommand> CreateCommandQPrintCommandInjection()
{
    return std::make_shared<PrintCommandInjection>([](){
        std::cout << "Injection std::function" << std::endl;
        return false;
    }, 
    std::chrono::milliseconds(100));
}

std::shared_ptr<ICommand> CreateCommandQuit()
{
    return std::make_shared<QuitCommand>();
}  */

std::shared_ptr<ICommand> CreateReadCommand()
{
    return std::make_shared<ReadCommand>();
}

class TerminalInputProxy : public IInputProxy 
{
    std::shared_ptr<IKeyArgs> GetKeyArgs(int fd, IListener::Mode mode)
    {
        // Read buffer from fd
        char buf[256];
        ssize_t n = read(fd, buf, sizeof(buf) - 1);
        // if (0 < n)
        // {
        //     buf[n] = '\0';
        // }

        // if (0 == strcmp("quit\n", buf))
        // {
        //     std::cout << "stop arrive: " << buf << std::endl;
            
        // }
        return std::make_shared<ReadArgs>(123,456,0);
    }
};


}

int main()
{
    // Init input-proxy map:
    std::cout << "starting Framework with master" << std::endl;

    // defining a mode_fd -> InputProxt map
    std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> input_proxy_map;

    // defining one type of InputProxy from type: TerminalProxy
    // the TerminalProxy is the logic of how to treat inputs (some sttring or quit string)
    std::shared_ptr<IInputProxy> input_proxy = std::make_shared<TerminalInputProxy>();


    //inserting the TerminalInputProxy to the map
    // TerminalProxy using fd: STDIN_FILENO(0) and Read Mode
    input_proxy_map[std::pair<IListener::Mode,int>(IListener::READ, STDIN_FILENO)] = input_proxy;

    // Init creators list: KeyTypes::
    std::map<int, std::shared_ptr<ICommand>(*)()> command_creators;

    // isnert the commands to the map
    command_creators[KeyTypes::READ_ARGS] = CreateReadCommand;
    // command_creators[Task_Types::PRINTINJECTION] = CreateCommandQPrintCommandInjection;
    // command_creators[Task_Types::QUIT] = CreateCommandQuit;

    std::string plugins_folder_path_name = "/home/adir/git/cpp/project/plugins";

    ilrd::Framework framework(input_proxy_map,command_creators,plugins_folder_path_name);

    framework.Run(); 
    
    // Nothing else.

    return 0;
}

/* 
if handleton changed:

g++ -fPIC -shared -I./include \
-I./project/Utils/include \
-I./project/Framework/include \
-I./project/Master/include \
 -I./project/Master/include -o libmasterhandleton.so /home/adir/git/cpp/project/Master/src/MasterHandletonImplementer.cpp 

 
clear;\
clear;g++ -std=c++23     -O2 \
-I./include \
-I./project/Utils/include \
-I./project/Framework/include \
-I./project/Master/include \
project/Framework/test/ProjectMasterTest.cpp \
project/Framework/src/FrameWorkTask.cpp \
project/Framework/src/InputMediator.cpp \
project/Framework/src/Framework.cpp \
project/Master/src/MasterCommands.cpp \
project/Master/src/RaidManager.cpp \
project/Master/src/MinionProxy.cpp \
project/Master/src/ResponseManager.cpp \
src/ThreadPool.cpp \
src/LinuxFdListener.cpp \
src/AsyncInjection.cpp \
src/Reactor.cpp \
src/Scheduler.cpp \
-L. -lmasterhandleton -ldl \
-o project_master_exe
    

*/
/*
LD_LIBRARY_PATH=. ./project_master_exe 1
*/


