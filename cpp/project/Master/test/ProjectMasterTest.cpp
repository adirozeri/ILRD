#include <memory>
#include <map>
#include <string>
#include <ctime>
#include <chrono>
#include <iostream>
#include <signal.h>

#include "Framework.hpp"
#include "MasterArgs.hpp"
#include "MasterCommands.hpp"
#include "RaidManager.hpp"
#include "NBDProxy.hpp"
#include "ResponseProxy.hpp"
#include "nbd.hpp"
#include "AMessageHeader.hpp"
#include "Messages.hpp"
#include "Logger.hpp"
#include "Singleton.hpp"
#include "Handleton.hpp"
#include "Factory.hpp"

using namespace ilrd;

namespace ilrd
{

/*
 * Message factory creators
 */
static std::shared_ptr<AMessageHeader> CreateReadMessage()
{
    return std::make_shared<ReadMessage>();
}

static std::shared_ptr<AMessageHeader> CreateWriteMessage()
{
    return std::make_shared<WriteMessage>();
}

static std::shared_ptr<AMessageHeader> CreateReadResponseMessage()
{
    return std::make_shared<ReadResponseMessage>();
}

static std::shared_ptr<AMessageHeader> CreateWriteResponseMessage()
{
    return std::make_shared<WriteResponseMessage>();
}

/*
 * Command factory creators
 */
static std::shared_ptr<ICommand> CreateReadCommand()
{
    return std::make_shared<ReadCommand>();
}

static std::shared_ptr<ICommand> CreateWriteCommand()
{
    return std::make_shared<WriteCommand>();
}

/*
 * Temporary terminal proxy for testing
 */
class TerminalInputProxy : public IInputProxy
{
public:
    std::shared_ptr<IKeyArgs> GetKeyArgs(int fd, IListener::Mode mode)
    {
        (void)mode;
        char buf[256];
        ssize_t n = read(fd, buf, sizeof(buf) - 1);
        (void)n;
        return std::make_shared<WriteArgs>(123, 456, 111, buf);
    }
};

static void InitLogger()
{
    std::cout << "Initializing Logger" << std::endl;
    std::string file_path =
        "/home/adir/git/cpp/project/Master/logs/log_master_idx.txt";

    Logger* logger = Singleton<Logger>::GetInstance();
    logger->SetFilePath(file_path.c_str());
    logger->Start();

    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[Main::InitLogger] logger started, file: " + file_path);
}

static void InitSignals()
{
    struct sigaction sa;
    sa.sa_handler = SIG_IGN;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGPIPE, &sa, nullptr);

    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[Main::InitSignals] SIGPIPE ignored");
}

static void InitMessageFactory()
{
    Handleton<Factory<AMessageHeader, int>>::GetInstance()->Add(MESSAGE_TYPE::READ, CreateReadMessage);
    Handleton<Factory<AMessageHeader, int>>::GetInstance()->Add(MESSAGE_TYPE::WRITE, CreateWriteMessage);
    Handleton<Factory<AMessageHeader, int>>::GetInstance()->Add(MESSAGE_TYPE::READ_RESPONSE, CreateReadResponseMessage);
    Handleton<Factory<AMessageHeader, int>>::GetInstance()->Add(MESSAGE_TYPE::WRITE_RESPONSE, CreateWriteResponseMessage);

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::InitMessageFactory] message factory initialized");
}

static std::map<int, std::shared_ptr<ICommand>(*)()> InitCommandCreators()
{
    std::map<int, std::shared_ptr<ICommand>(*)()> command_creators;
    command_creators[KeyTypes::READ_ARGS]  = CreateReadCommand;
    command_creators[KeyTypes::WRITE_ARGS] = CreateWriteCommand;

    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[Main::InitCommandCreators] command creators initialized");

    return command_creators;
}

static std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>>InitInputProxyMap(int num)
{
    std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> input_proxy_map;

    std::shared_ptr<IInputProxy> terminal_proxy = std::make_shared<TerminalInputProxy>();
    input_proxy_map[{IListener::READ, STDIN_FILENO}] = terminal_proxy;

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::InitInputProxyMap] TerminalInputProxy registered on stdin");

    Handleton<ResponseProxy>::GetInstance()->Init(12345);
    int response_fd = Handleton<ResponseProxy>::GetInstance()->GetFd();
    input_proxy_map[{IListener::READ, response_fd}] = std::shared_ptr<IInputProxy>(Handleton<ResponseProxy>::GetInstance(), [](IInputProxy*){});

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::InitInputProxyMap] ResponseProxy registered on fd: " + std::to_string(response_fd));


    std::string dev_path = "/dev/nbd" + std::to_string(num);
    Handleton<NBDProxy>::GetInstance()->Init(dev_path.c_str(), 12ULL * 1024 * 1024);
    int nbd_fd = Handleton<NBDProxy>::GetInstance()->GetFd();
    std::cout << "[Main::InitInputProxyMap] NBDProxy registered on fd: " << std::to_string(nbd_fd) << " device: " << dev_path << std::endl;
    input_proxy_map[{IListener::READ, nbd_fd}] = std::shared_ptr<IInputProxy>(Handleton<NBDProxy>::GetInstance(), [](IInputProxy*){});
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::InitInputProxyMap] NBDProxy registered on fd: " + std::to_string(nbd_fd) + " device: " + dev_path);
    

    return input_proxy_map;
}

} /* namespace ilrd */
 
int main(int argc, char* argv[])
{
    ilrd::InitLogger();
    uint16_t ports[3] = {5001, 5002, 5003};
    std::string ips[3] = {"127.0.0.1", "127.0.0.1", "127.0.0.1"};

    if (3 == argc)
    {
        ips[0] = argv[1];
        ports[0] = static_cast<uint16_t>(std::atoi(argv[2]));
    }
    if (5 == argc)
    {
        ips[0] = argv[1];
        ports[0] = static_cast<uint16_t>(std::atoi(argv[2]));
        ips[1] = argv[3];
        ports[1] = static_cast<uint16_t>(std::atoi(argv[4]));
    }
    if (7 == argc)
    {
        ips[0] = argv[1];
        ports[0] = static_cast<uint16_t>(std::atoi(argv[2]));
        ips[1] = argv[3];
        ports[1] = static_cast<uint16_t>(std::atoi(argv[4]));
        ips[2] = argv[5];
        ports[2] = static_cast<uint16_t>(std::atoi(argv[6]));
    }

    for (int i = 0; i < 3; ++i)
    {
        std::cout << "Minion " << i << ": " << ips[i] << ":" << ports[i] << std::endl;
    }
    int num = 0;
    std::cout << "Select NBD number: ";
    std::cin >> num;

    ilrd::InitSignals();
    ilrd::InitMessageFactory();

    Handleton<RaidManager>::GetInstance()->Init(ips, ports);
    Singleton<Logger>::GetInstance()->Log(Message::INFO,"[Main::main] RaidManager initialized");

    std::map<int, std::shared_ptr<ICommand>(*)()> command_creators = ilrd::InitCommandCreators();

    std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>> input_proxy_map = ilrd::InitInputProxyMap(num);

    std::string plugins_folder = "/home/adir/git/cpp/project/plugins";

    ilrd::Framework framework(input_proxy_map, command_creators, plugins_folder);

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Main::main] Framework initialized, starting");

    std::cout << "Master running" << std::endl;
    framework.Run();
    std::cout << "Master finished" << std::endl;

    return 0;
}

/* 
g++ -std=c++23 -g \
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
project/Master/src/ResponseProxy.cpp \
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
scp /home/adir/git/cpp/project_minion_exe tomas@10.10.1.95:/home/tomas/fromadir/

*/