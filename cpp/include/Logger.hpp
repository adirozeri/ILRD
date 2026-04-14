#ifndef ILRD_RD175_LOGGER_HPP
#define ILRD_RD175_LOGGER_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>
#include <thread>
#include <vector>
#include "Singleton.hpp"
#include "WaitableQueue.hpp"
#include "Handleton.hpp"
namespace ilrd
{
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      Message                                   ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
class Message
{
public:
    enum LogLevel
    {
        DEBUG,
        INFO,
        WARNING,
        ERROR
    };
    Message(){};
    Message(LogLevel level, const std::string& text);
    std::string Concatenate() const;
    inline struct timespec GetTime() const
    {
        return m_time;
    }
    
private:
    std::string GetEnumString() const;
    struct timespec m_time;
    LogLevel m_level;
    std::string m_text;

};
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      MessageComparator                           ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
class MessageComparator
{
public:
    bool operator()(const Message& lhs, const Message& rhs) const;
};
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      Logger                                      ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
class Logger
{
public:
    void Log(enum Message::LogLevel level, std::string message);
    void SetFilePath(const char* file_path);
    void Start();
private:
    void WriteLoop();
    ~Logger();

    Logger();
    friend class Singleton<Logger>;
    friend class Handleton<Logger>;
    
    const char* s_filePath;
    bool m_is_running;
    std::thread m_write_thread;
    WaitableQueue<Message, PriorityQueue<Message, std::vector<Message>, MessageComparator>> m_messages;
};

} // namespace ilrd

#endif // ILRD_RD175_LOGGER_HPP


