#include <iostream>
#include <memory>
#include <map>

#include "Framework.hpp"
#include "MasterProxy.hpp"
#include "MinionArgs.hpp"
#include "MinionCommands.hpp"
#include "InputProxy.hpp"
#include "Logger.hpp"
#include "Singleton.hpp"
#include "Handleton.hpp"
#include "AMessageHeader.hpp"
#include "Messages.hpp"
#include "MinionStorageManager.hpp"

using namespace ilrd;

static std::shared_ptr<MasterProxy> g_master_proxy;
std::shared_ptr<ICommand> CreateReadCommand() { return std::make_shared<MinionReadCommand>(g_master_proxy);}
std::shared_ptr<ICommand> CreateWriteCommand() { return std::make_shared<MinionWriteCommand>(g_master_proxy);}

std::shared_ptr<AMessageHeader> CreateReadMessage() { return std::make_shared<ReadMessage>();}
std::shared_ptr<AMessageHeader> CreateWriteMessage() { return std::make_shared<WriteMessage>();}

static void InitLogger(int idx)
{
    Logger* logger = Singleton<Logger>::GetInstance();
    std::string file_path = "/home/adir/git/cpp/project/Minion/logs/log_minion_idx" +
        std::to_string(idx) + ".txt";
    logger->SetFilePath(file_path.c_str());
    logger->Start();
    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "Logger initialized for minion index " + std::to_string(idx));
}

static void InitStorage(  uint16_t listen_port)
{
    Singleton<StorageManager>::GetInstance()->Init(listen_port);
    Singleton<Logger>::GetInstance()->Log(Message::INFO,"StorageManager initialized for port " + std::to_string(listen_port));
}

static void InitMessageFactory()
{
    Handleton<Factory<AMessageHeader, int>>::GetInstance()->Add(MESSAGE_TYPE::READ, CreateReadMessage);
    Handleton<Factory<AMessageHeader, int>>::GetInstance()->Add(MESSAGE_TYPE::WRITE, CreateWriteMessage);
    Singleton<Logger>::GetInstance()->Log(Message::INFO,"Message factories initialized");
}

static std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> BuildInputProxyMap(std::string master_ip_address, uint16_t minion_listen_port)
{
    std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> input_proxy_map;

    g_master_proxy = std::make_shared<MasterProxy>(minion_listen_port, master_ip_address.c_str(), 12345);
    input_proxy_map[std::pair<IListener::Mode, int>(IListener::READ, g_master_proxy->GetFd())] = g_master_proxy;

    Singleton<Logger>::GetInstance()->Log(Message::INFO,"MasterProxy created with fd=" + std::to_string(g_master_proxy->GetFd()));

    return input_proxy_map;
}

static std::map<int, std::shared_ptr<ICommand>(*)()> BuildCommandCreators()
{
    std::map<int, std::shared_ptr<ICommand>(*)()> command_creators;
    command_creators[KeyTypes::READ_ARGS]  = CreateReadCommand;
    command_creators[KeyTypes::WRITE_ARGS] = CreateWriteCommand;
    return command_creators;
}

int main(int argc, char* argv[])
{
    if (3 != argc)
    {
        std::cerr << "enter ip_address and port" << std::endl;
        return 1;
    }

    // int idx = atoi(argv[1]);
    // uint16_t listen_port = uint16_t(5000 + idx);

    std::string master_ip_address = argv[1];
    uint16_t minion_listen_port = static_cast<uint16_t>(std::atoi(argv[2]));
    std::cout << "Sending to ip_adress " << master_ip_address << " on port " << minion_listen_port << std::endl;

    InitLogger(minion_listen_port);
    std::cout << "InitLogger passed" << std::endl;

    InitStorage(minion_listen_port);
    std::cout << "InitStorage passed" << std::endl;

    InitMessageFactory();
    std::cout << "InitMessageFactory passed" << std::endl;


    std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> input_proxy_map = BuildInputProxyMap(master_ip_address, minion_listen_port);
    std::cout << "BuildInputProxyMap passed" << std::endl;

    std::map<int, std::shared_ptr<ICommand>(*)()> command_creators = BuildCommandCreators();
    std::cout << "BuildCommandCreators passed" << std::endl;

    Framework minion_framework(input_proxy_map, command_creators, "./plugins");
    std::cout << "Framework passed" << std::endl;

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "Minion started");
    std::cout << "minion started" << std::endl;
    minion_framework.Run();

    return 0;
}


/* 
    g++ -fPIC -shared \
    -I./include \
    -I./project/Utils/include \
    -I./project/Framework/include \
    -I./project/Master/include \
    -o libminionhandleton.so \
    project/Minion/src/MinionHandletonImplementer.cpp


g++ -std=c++23 -g \
-I./include \
-I./project/Utils/include \
-I./project/Framework/include \
-I./project/Minion/include \
-I./project/Master/include \
project/Minion/test/RunMinion.cpp \
project/Framework/src/FrameWorkTask.cpp \
project/Framework/src/InputMediator.cpp \
project/Framework/src/Framework.cpp \
project/Minion/src/MinionCommands.cpp \
project/Minion/src/MasterProxy.cpp \
src/Logger.cpp \
src/ThreadPool.cpp \
src/LinuxFdListener.cpp \
src/AsyncInjection.cpp \
src/Reactor.cpp \
src/Scheduler.cpp \
-L. -lminionhandleton -ldl \
-o project_minion_exe
    
LD_LIBRARY_PATH=. ./project_minion_exe 1

~/git/cpp:
LD_LIBRARY_PATH=/home/adir/git/cpp gdb --nx --args ./project_minion_exe 1
catch throw
run

*/