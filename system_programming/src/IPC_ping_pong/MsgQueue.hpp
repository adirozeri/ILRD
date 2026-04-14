#ifndef ILRD_RD175_MSGQUEUE_HPP
#define ILRD_RD175_MSGQUEUE_HPP

#include <cstddef>
#include <sys/stat.h>
#include <iostream>
#include <fcntl.h>
#include <mqueue.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

const size_t MSG_SIZE = 8192;
class MQueue
{
public:
    MQueue(const char* name_) : m_name(StrDup(name_))
    {
        m_mq = mq_open(m_name, O_CREAT | O_RDWR, 0644, NULL);
        if (-1 == m_mq)
        {
            std::cout << "mq_open failed: " << strerror(errno) << std::endl;
        }
    }
    ~MQueue() throw()
    {
        mq_close(m_mq);
        // mq_unlink(m_name);
        delete[] m_name;
    }

    void Write(const char* data, size_t size, unsigned int priority) const
    {
        if (-1 == mq_send(m_mq, data, size, priority))
        {       
            std::cout << "write failed: " << strerror(errno) << std::endl;
        }
    }
    void Read(char* buffer, size_t len, unsigned int* priority)
    {
        if (-1 == mq_receive(m_ mq, buffer, len, priority))
        {
            std::cout << "read failed: " << strerror(errno) << std::endl;
        }
    }

private:
    char* StrDup(const char* str)
    {
        size_t len = strlen(str) + 1;
        char* tmp = new char[len];
        strncpy(tmp, str, len);
        return tmp;
    }
    const char* m_name;
    mqd_t m_mq;
};


#endif // ILRD_RD175_MSGQUEUE_HPP