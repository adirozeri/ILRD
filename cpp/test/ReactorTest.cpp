#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>
#include <unistd.h> /* read */

#include "Reactor.hpp"
#include "LinuxFdListener.hpp"

using namespace ilrd;

// using ActionFunc = std::function<void(int fd,IListener::Mode mode)>;


void callback_terminal(int fd, IListener::Mode mode)
{
    char buf[256];
    ssize_t n = 0;

    n = read(fd, buf, sizeof(buf) - 1);
    if (0 < n)
    {
        buf[n] = '\0';
        std::cout << "callback_terminal: " << buf << std::endl;
    }
}
class Stopper
{
public:
    Stopper(Reactor& this_reactor) : m_reactor(this_reactor) {}
    void operator()(int fd, IListener::Mode mode)
    {
        char buf[256];
        ssize_t n = 0;

        n = read(fd, buf, sizeof(buf) - 1);
        if (0 < n)
        {
            buf[n] = '\0';
            std::cout << "Stopper: " << buf << std::endl;
        }
        if (0 == strcmp("stop\n", buf))
        {
            std::cout << "stop arrive: " << buf << std::endl;
            m_reactor.Stop();
        }
        if (0 == strcmp("run\n", buf))
        {
            std::cout << "run arrive: " << buf << std::endl;
            m_reactor.Run();
        }
        if (0 == strcmp("remove\n", buf))
        {
            std::cout << "remove arrive: " << buf << std::endl;
            m_reactor.RemoveFd(fd,mode);
        }
    }
    Reactor& m_reactor;
};

int main()
{

    Reactor reactor(new LinuxFdListener);
    
    int pipefd[2];
    pipe(pipefd);

    // reactor.AddFd(0,       IListener::Mode::READ, callback_terminal);
/* 
    reactor.AddFd(0, IListener::Mode::READ, 
    [&reactor](int fd, IListener::Mode mode)    
    {
        char buf[256];
        ssize_t n = 0;

        n = read(fd, buf, sizeof(buf) - 1);
        if (0 < n)
        {
            buf[n] = '\0';
            std::cout << "Lambda: " << buf << std::endl;
            reactor.Stop();
        }
    });
*/

/*  
    Stopper stopper(reactor);
    reactor.AddFd(0, IListener::Mode::READ, stopper);    
 */    
    reactor.AddFd(pipefd[0], IListener::Mode::READ, [&reactor](int fd, IListener::Mode mode)
    {
        char buf[256];
        ssize_t n = read(fd, buf, sizeof(buf) - 1);
        if (0 < n)
        {
            buf[n] = '\0';
            std::cout << "pipe reader got: " << buf << std::endl;
        }
        if (0 == strcmp("stop\n", buf))
        {
            std::cout << "stop arrive: " << buf << std::endl;
            reactor.Stop();
        }
    });

    reactor.AddFd(0, IListener::Mode::READ, [pipefd](int fd, IListener::Mode mode)
    {
        char buf[256];
        ssize_t n = read(fd, buf, sizeof(buf) - 1);
        if (0 < n)
        {
            write(pipefd[1], buf, n);
            std::cout << "stdin got: " << buf << std::endl;

        }
    });

    std::cout << "Starting Reactor" << std::endl;
    reactor.Run();
    return 0;
}
