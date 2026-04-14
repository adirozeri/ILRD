#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include <fcntl.h>
#include <unistd.h>
#include <sstream> /* ostringprint */
#include <ctime>
#include <thread>
#include "Logger.hpp"

namespace ilrd
{
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      Message                                     ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
Message::Message(const LogLevel level, const std::string& msg)
    : m_level(level), m_text(msg)
{
    ::clock_gettime(CLOCK_REALTIME, &m_time);
}
std::string Message::Concatenate() const
{
    std::ostringstream oss;
    std::tm* tm_info = std::localtime(&m_time.tv_sec);
    char buffer[20] = {};

    std::strftime(buffer, sizeof(buffer), "%d/%m/%Y %H:%M:%S", tm_info);
    // m_time = buffer;

    oss << buffer << " [" << GetEnumString() << "] " << m_text << '\n';
    return oss.str();
}

std::string Message::GetEnumString() const
{
    switch (m_level)
    {
    case DEBUG:
        return "DEBUG";
    case INFO:
        return "INFO";
    case WARNING:
        return "WARNING";
    case ERROR:
        return "ERROR";
    }
    return "UNKNOWN";
}
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      MessageComparator                           ║
//╚══════════════════════════════════════════════════════════════════════════════════╝

bool MessageComparator::operator()(const Message& lhs,
                                   const Message& rhs) const
{
    if (lhs.GetTime().tv_sec != rhs.GetTime().tv_sec)
    {
        return lhs.GetTime().tv_sec > rhs.GetTime().tv_sec;
    }
    return lhs.GetTime().tv_nsec > rhs.GetTime().tv_nsec;
}



//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      Logger                                      ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
Logger::Logger() : m_is_running(true)
{
    
}

void Logger::Start() 
{
    // m_write_thread(WriteLoop);
    m_write_thread = std::thread([this](){ WriteLoop(); });

    Log(Message::INFO," starting Logger");
}

void Logger::WriteLoop()
{
    int fd = open(s_filePath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (0 > fd)
    {
        perror("open failed in logger WriteLoop");
        return;
    }

    while (m_is_running )
    {
        Message msg;
        m_messages.Pop(msg);
        std::string buf = msg.Concatenate();
        size_t len = buf.size();
        ssize_t result = write(fd, buf.c_str(), len);
        if (result == -1)
        {
            perror("write");
            return;
        }
    }
    close(fd);

}

void Logger::Log(enum Message::LogLevel level, std::string message)
{
    Message msg(level, message);
    m_messages.Push(msg);
    // std::cout << "message pushed" << std::endl;
}

Logger::~Logger()
{
    m_is_running = false;
    m_write_thread.join();
}

void Logger::SetFilePath(const char* file_path)
{
    s_filePath = file_path;
}

} // namespace ilrd