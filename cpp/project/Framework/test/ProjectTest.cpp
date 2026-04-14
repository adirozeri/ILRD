// #include <cstdlib> /* size_t */
// #include <cstring> /* strcpy */
// #include <cassert> /*  assert  */
// #include <iostream>
#include <memory>

#include "Project.hpp"

using namespace ilrd;

namespace ilrd
{
////////////////////////////////////////////
// Fron now on - test code (not generic): //
////////////////////////////////////////////

// At least one IInputProxy implementations (e.g. for terminal)


enum Task_Types
{
    PRINT,
    PRINTINJECTION,
    QUIT
};

// At least two IKeyTask implementations (e.g. for any key, and a separate one for 'q')
class PrintKeyArgs : public IKeyArgs 
{
public:
    PrintKeyArgs(std::string str): m_str(str) {}

    int GetKey() { return PRINT;}
    
    std::string m_str;
};

class PrintCommand : public ICommand  
{
    std::unique_ptr<WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> task)
    {
        std::shared_ptr<PrintKeyArgs> derived_task = std::dynamic_pointer_cast<PrintKeyArgs>(task);

        std::cout << "PrintCommand: " << derived_task->m_str << std::endl;

        return NULL;
    }
};

class QuitKeyArgs : public IKeyArgs 
{
    int GetKey()
    {
        return QUIT;
    }
};

class QuitCommand : public ICommand
{
    std::unique_ptr<WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> task)
    {
        std::cout << "Bye" << std::endl;
        Singleton<ThreadPool>::GetInstance()->Pause();
        exit(0);
    }
};

class PrintInjectionKeyArgs : public IKeyArgs 
{
public:
    PrintInjectionKeyArgs(std::string str): m_str(str) {/* std::cout << "created" << std::endl; */}

    int GetKey() { return PRINTINJECTION;}
    
    std::string m_str;

};
class PrintCommandInjection : public ICommand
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
};


std::shared_ptr<ICommand> CreateCommandPrint()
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
}

class TerminalInputProxy : public IInputProxy 
{
    std::shared_ptr<IKeyArgs> GetKeyArgs(int fd, IListener::Mode mode)
    {
        // Read buffer from fd
        char buf[256];
        ssize_t n = read(fd, buf, sizeof(buf) - 1);
        if (0 < n)
        {
            buf[n] = '\0';
        }
        if (0 == strcmp("quit\n", buf))
        {
            std::cout << "stop arrive: " << buf << std::endl;
            return std::make_shared<QuitKeyArgs>();
        }
        else if (0 == strcmp("injection\n", buf))
        {
            return std::make_shared<PrintInjectionKeyArgs>(buf);
        }
        else
        {
            return std::make_shared<PrintKeyArgs>(buf);
        }
    }
};


}

int main()
{
    // Init input-proxy map:
    std::cout << "starting Framework" << std::endl;
    std::shared_ptr<IInputProxy> input_proxy = std::make_shared<TerminalInputProxy>();
    std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> input_proxy_map;
    input_proxy_map[std::pair<IListener::Mode,int>(IListener::READ, STDIN_FILENO)] = input_proxy;

    // Init creators list:
    std::map<int, std::shared_ptr<ICommand>(*)()> command_creators;
    command_creators[Task_Types::PRINT] = CreateCommandPrint;
    command_creators[Task_Types::PRINTINJECTION] = CreateCommandQPrintCommandInjection;
    command_creators[Task_Types::QUIT] = CreateCommandQuit;

    std::string plugins_folder_path_name = "/home/adir/git/cpp/project/plugins";

    ilrd::Framework framework(input_proxy_map,command_creators,plugins_folder_path_name);

    framework.Run(); 
    
    // Nothing else.

    return 0;
}

/* 
clear;\
g++ -std=c++23 \
    -O2 \
    -I./include \
    -I./project/include \
    project/test/ProjectTest.cpp \
    project/src/FrameWorkTask.cpp \
    project/src/InputMediator.cpp \
    project/src/Project.cpp \
    src/ThreadPool.cpp \
    src/LinuxFdListener.cpp \
    src/AsyncInjection.cpp \
    src/Reactor.cpp \
    src/Scheduler.cpp \
    -o project_exe && ./project_exe
*/

/* u8i.=xWLr(tHSAc */