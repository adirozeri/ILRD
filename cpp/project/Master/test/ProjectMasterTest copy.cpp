// #include <cstdlib> /* size_t */
// #include <cstring> /* strcpy */
// #include <cassert> /*  assert  */
// #include <iostream>
#include <memory>

#include "Framework.hpp"
#include "MasterArgs.hpp"
#include "MasterCommands.hpp"
#include "RaidManager.hpp"
#include "NBDProxy.hpp"
#include "UDP.hpp"
#include "nbd.hpp"
#include "AMessageHeader.hpp"
#include "Messages.hpp"
#include "ResponseProxy.hpp"

using namespace ilrd;

namespace ilrd

{

std::shared_ptr<AMessageHeader> CreateReadMessage() 
{   
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::CreateReadMessage] Factory called");
    return std::make_shared<ReadMessage>();
}
std::shared_ptr<AMessageHeader> CreateWriteMessage() 
{   
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::CreateWriteMessage] Factory called");
    return std::make_shared<WriteMessage>();
}
std::shared_ptr<AMessageHeader> CreateReadResponseMessage() 
{   
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::CreateReadResponseMessage] Factory called");
    return std::make_shared<ReadResponseMessage>();
}
std::shared_ptr<AMessageHeader> CreateWriteResponseMessage() 
{   
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::CreateWriteResponseMessage] Factory called");
    return std::make_shared<WriteResponseMessage>();
}
/////////////////////////////////////////////////////////////////////////////////////
std::shared_ptr<ICommand> CreateReadCommand() 
{   
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::CreateReadCommand] Factory called");
    return std::make_shared<ReadCommand>();
}
std::shared_ptr<ICommand> CreateWriteCommand() 
{   
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::CreateWriteCommand] Factory called");
    return std::make_shared<WriteCommand>();
}
std::shared_ptr<ICommand> CreateParseReadResponseCommand() 
{   
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::CreateParseReadResponseCommand] Factory called");
    return std::make_shared<ParseReadResponseCommand>();
}
std::shared_ptr<ICommand> CreateParseWriteResponseCommand() 
{   
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::CreateParseWriteResponseCommand] Factory called");
    return std::make_shared<ParseWriteResponseCommand>();
}


class TerminalInputProxy : public IInputProxy 
{
    std::shared_ptr<IKeyArgs> GetKeyArgs(int fd, IListener::Mode mode)
    {
        Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::TerminalInputProxy::GetKeyArgs] called with fd: " + std::to_string(fd) + " and mode: " + std::to_string(mode));
        // Read buffer from fd
        char buf[256];
        ssize_t n = read(fd, buf, sizeof(buf) - 1);
        return std::make_shared<WriteArgs>(123,456,111, buf);
    }
};

}

int main(int argc, char* argv[])
{
    struct sigaction sa;
    sa.sa_handler = SIG_IGN;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGPIPE, &sa, nullptr);
    
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] SIGPIPE signal ignored");
    UDPServerSocket master_recv_socket(12345);
    int response_fd = master_recv_socket.GetSocket();
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] UDPServerSocket created and bound to port 12345, response_fd: " + std::to_string(response_fd));
    // Init input-proxy map:
    Logger* logger = Singleton<Logger>::GetInstance();

    // auto now = std::chrono::system_clock::now();
    // std::time_t t = std::chrono::system_clock::to_time_t(now);
    // std::tm* tm_info = std::localtime(&t);
    // char timestamp[20] = {};
    // std::strftime(timestamp, sizeof(timestamp), "%m_%d_%H_%M_%S", tm_info);

    // std::string file_path = "/home/adir/git/cpp/project/Master/logs/log_master_idx" + std::string(timestamp) + ".txt";
    std::string file_path = "/home/adir/git/cpp/project/Master/logs/log_master_idx.txt";
    logger->SetFilePath(file_path.c_str());
    logger->Start();   
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] ProjectMasterTest started, log file: " + file_path);

    Handleton<RaidManager>::GetInstance();
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] RaidManager handleton instance created");
    // defining a mode_fd -> InputProxt map
    std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> input_proxy_map;

    // defining one type of InputProxy from type: TerminalProxy
    // the TerminalProxy is the logic of how to treat inputs (some sttring or quit string)
    std::shared_ptr<IInputProxy> input_proxy = std::make_shared<TerminalInputProxy>();
    std::shared_ptr<IInputProxy> nbd_proxy = std::make_shared<NBDProxy>();
    std::shared_ptr<IInputProxy> response_proxy = std::make_shared<ResponseProxy>();
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] Input proxies created");
    //inserting the TerminalInputProxy to the map
    // TerminalProxy using fd: STDIN_FILENO(0) and Read Mode
    input_proxy_map[std::pair<IListener::Mode, int>(IListener::READ, STDIN_FILENO)] = input_proxy;
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] TerminalInputProxy added to input proxy map with fd: " + std::to_string(STDIN_FILENO) + " and mode: " + std::to_string(IListener::READ));
    if (2 == argc)
    {
        Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] NBD mode enabled");

        std::string dev_path = "/dev/nbd" + std::string(argv[1]);

        int nbd_fd = ilrd::NBD::Init(dev_path.c_str(), 12ULL * 1024 * 1024);

        if (-1 == nbd_fd)
        {
            Singleton<Logger>::GetInstance()->Log(
                Message::ERROR,
                "[Main::main] NBD::Init failed for device: " + dev_path);
            return 1;
        }

        Singleton<Logger>::GetInstance()->Log(
            Message::INFO,
            "[Main::main] NBD::Init succeeded, nbd_fd: " + std::to_string(nbd_fd));

        input_proxy_map[{IListener::READ, nbd_fd}] = nbd_proxy;

        Singleton<Logger>::GetInstance()->Log(
            Message::INFO,
            "[Main::main] NBDProxy added to input proxy map with fd: " + std::to_string(nbd_fd));
    }

    input_proxy_map[{IListener::READ, response_fd}] = response_proxy;
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] ResponseProxy added to input proxy map with fd: " + std::to_string(response_fd) + " and mode: " + std::to_string(IListener::READ));
    // Init creators list: KeyTypes::
    std::map<int, std::shared_ptr<ICommand>(*)()> command_creators;

    // isnert the commands to the map
    command_creators[KeyTypes::READ_ARGS] = CreateReadCommand;
    command_creators[KeyTypes::WRITE_ARGS] = CreateWriteCommand;
    command_creators[KeyTypes::READ_RESPONSE_ARGS] = CreateParseReadResponseCommand;
    command_creators[KeyTypes::WRITE_RESPONSE_ARGS] = CreateParseWriteResponseCommand;
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] Command creators initialized");

    Handleton<Factory<AMessageHeader, int>>::GetInstance()->Add(MESSAGE_TYPE::READ, CreateReadMessage);
    Handleton<Factory<AMessageHeader, int>>::GetInstance()->Add(MESSAGE_TYPE::WRITE, CreateWriteMessage);
    Handleton<Factory<AMessageHeader, int>>::GetInstance()->Add(MESSAGE_TYPE::READ_RESPONSE, CreateReadResponseMessage);
    Handleton<Factory<AMessageHeader, int>>::GetInstance()->Add(MESSAGE_TYPE::WRITE_RESPONSE, CreateWriteResponseMessage);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] Message factories initialized");

    std::string plugins_folder_path_name = "/home/adir/git/cpp/project/plugins";

    ilrd::Framework framework(input_proxy_map,command_creators,plugins_folder_path_name);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "**********************************************************************");
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] Framework init completed");
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "**********************************************************************");

    std::cout << "Master running" << std::endl;
    framework.Run(); 
    std::cout << "Master finished" << std::endl;
    // Nothing else.

    return 0;
}

/* 
if handleton changed:

g++ -fPIC -shared -I./include \
-I./project/Utils/include \
-I./project/Framework/include \
-I./project/Master/include \
 -I./project/Master/include \
 -o libmasterhandleton.so \
 /home/adir/git/cpp/project/Master/src/MasterHandletonImplementer.cpp


 
clear;\
clear;g++ -std=c++23 -g \
-I./include \
-I./project/Utils/include \
-I./project/Framework/include \
-I./project/Master/include \
-I./project/NBD/include \
/home/adir/git/cpp/project/Master/test/ProjectMasterTest.cpp \
project/Framework/src/FrameWorkTask.cpp \
project/Framework/src/InputMediator.cpp \
project/Framework/src/Framework.cpp \
project/Master/src/MasterCommands.cpp \
project/Master/src/RaidManager.cpp \
project/Master/src/MinionProxy.cpp \
project/Master/src/ResponseManager.cpp \
project/Master/src/NBDProxy.cpp \
project/NBD/src/nbd.cpp \
src/ThreadPool.cpp \
src/Logger.cpp \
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


