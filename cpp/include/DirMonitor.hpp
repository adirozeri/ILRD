
#ifndef ILRD_RD175_DIRMONITOR_HPP
#define ILRD_RD175_DIRMONITOR_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include <sys/inotify.h>
#include <unistd.h>   /* read, close */
#include <errno.h>    /* errno, EAGAIN */
#include <thread>

#include "Dispatcher.hpp"
#include "Logger.hpp"
#include "Singleton.hpp"
namespace ilrd
{

// dir_monitor.h

// An object of DirMonitor opens a thread which monitors a directory, and when a new dll file is added 
// to that directory it calls all registered callbacks (uses Dispatcher):

using MonitorDLLEvent = const std::string&;

class DirMonitor
{
public:
    DirMonitor(const std::string& path_name)
            : m_fd(-1), m_wd(-1)
    {
        m_fd = inotify_init1(0);
        if (m_fd == -1)
        {
            throw std::runtime_error(
            std::string("inotify_init1 failed: ") + ::strerror(errno));
        }

        m_wd = inotify_add_watch(m_fd, path_name.c_str(), IN_CLOSE_WRITE);
        if (-1 == m_wd)
        {
            ::close(m_fd);
            throw std::runtime_error(
                std::string("inotify_add_watch failed: ") + ::strerror(errno));
        }

        m_path = path_name.c_str();
        Singleton<Logger>::GetInstance()->Log(Message::INFO, "DirMonitor created for path: " + m_path);
        
    }

    ~DirMonitor()
    {
        if (-1 != m_wd)
        {
            ::inotify_rm_watch(m_fd, m_wd);
        }
        if (-1 != m_fd)
        {
            ::close(m_fd);
        }
        if (m_thread.joinable())
        {
            m_thread.join();
        }


    }

    void RegisterCallback_NewFileInDir(ACallback<MonitorDLLEvent>* callback)
    {
        m_dispatcher.Subscribe(callback);
        Singleton<Logger>::GetInstance()->Log(Message::INFO, "[DirMonitor::RegisterCallback_NewFileInDir] Registered new callback to DirMonitor for new file in directory event");
    }
    
    // Starts the monitoring thread:
    void Run()
    {
        m_thread = std::thread(&DirMonitor::ThreadRun, this);
        Singleton<Logger>::GetInstance()->Log(Message::INFO, "[DirMonitor::Run] DirMonitor thread started for path: " + m_path);
    }
private:

    void ThreadRun()
    {
        const size_t BUF_SIZE = 4096;
        char buf[BUF_SIZE];
        ssize_t num_read = 0;

        
        for (;;)
        {
            num_read = ::read(m_fd, buf, BUF_SIZE);
            if (-1 == num_read)
            {
                if (errno == EINTR)
                {
                    continue;
                }
                throw std::runtime_error(std::string("read failed: ") + ::strerror(errno));
            }
            const char* ptr = buf;
            while (ptr < buf + num_read)
            {
                const struct inotify_event* event = 
                    reinterpret_cast<const struct inotify_event*>(ptr);

                MonitorDLLEvent fileName = event->name;
                std::cout << m_path + "/" + fileName << std::endl;
                m_dispatcher.Broadcast(m_path + "/" + fileName);
                ptr += sizeof(struct inotify_event) + event->len;
            }
        }
    }

    Dispatcher<MonitorDLLEvent> m_dispatcher;
    std::string m_path;
    int m_fd; 
    int m_wd;
    std::thread m_thread;
};


} // namespace ilrd

#endif // ILRD_RD175_DIRMONITOR_HPP