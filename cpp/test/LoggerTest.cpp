#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include <sstream> /* ostringprint */
#include <thread>

#include "Logger.hpp"
#include "Singleton.hpp"



using namespace ilrd;


void WriteManyMessages()
{
    Logger* logger = Singleton<Logger>::GetInstance();
    size_t count = 200;
    for (size_t i = 0; i < count; i++)
    {
        logger->Log(Message::DEBUG, "main msg_" + std::to_string(i));
        
    }
}

class SomeApplication
{
public:
    void operator()()
    {
        Logger* logger = Singleton<Logger>::GetInstance();
        size_t count = 20000;
        for (size_t i = 0; i < count; i++)
        {
            std::ostringstream oss;
            oss << std::this_thread::get_id();
            logger->Log(Message::ERROR, oss.str() + " msg_" + std::to_string(i));
            
        }
    }
};
void MultiThreadLog()
{
    SomeApplication app1;
    SomeApplication app2;

    std::thread thread1(app1);
    std::thread thread2(app2);

    thread1.join();
    thread2.join();
}
int main()
{
    // WriteManyMessages();
    // MultiThreadLog();
    // WriteManyMessages();
    Logger* logger = Singleton<Logger>::GetInstance();
    logger->SetFilePath("/home/adir/git/cpp/not_to_git/logger1.txt");
    logger->Start();   
    logger->Log(Message::INFO, "main msg_1");
    sleep(100);
    return 0;
}
/*
clear;g++ -std=c++23 -O2 -I./include /home/adir/git/cpp/test/LoggerTest.cpp /home/adir/git/cpp/src/Logger.cpp -o logger_exe && ./logger_exe
*/