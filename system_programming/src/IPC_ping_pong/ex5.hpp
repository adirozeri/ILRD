#ifndef ILRD_RD175_SHAREDMEMORY_HPP
#define ILRD_RD175_SHAREDMEMORY_HPP

#include <iostream>
#include <sys/stat.h>
#include <fcntl.h>
#include <mqueue.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <errno.h>

class SharedMem
{
public:
    SharedMem(const char* path) : m_name(StrDup(path))
    {

        m_fd = shm_open(m_name, O_CREAT | O_EXCL | O_RDWR, 0644);
        if (-1 == m_fd)
        {
            if (EEXIST == errno)
            {
                m_fd = shm_open(m_name, O_RDWR, 0644);
                m_ptr = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, m_fd, 0);
            }
            else
            {
                std::cout << "shm_open failed: " << strerror(errno) << std::endl;
            }
            return;
        }
        if (-1 == ftruncate(m_fd, 4096))
        {
            std::cout << "ftruncate failed: " << strerror(errno) << std::endl;
        }
        
        m_ptr = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, m_fd, 0);
        
        *(int*)m_ptr = 0;
    
    }

    
    ~SharedMem()
    {
        munmap(m_ptr, 4096);
        close(m_fd);
        // shm_unlink(m_name);
        std::cout << "to fully unlink rub: rm /dev/shm" << m_name << std::endl;
        delete[] m_name;
    }

    void Write(const char* data)
    {
        int msg_count = MsgCount();
        memcpy((char*)m_ptr + (5 * msg_count) + sizeof(int), data, 5);
        UpdateMsgCount(++msg_count);
    }

    void Read(char* buffer, int msg_num)
    {
        int msg_count = MsgCount();
        if (msg_count < msg_num)
        {
            std::cout << "no msg to read" << std::endl;
            return;
        }
        memcpy(buffer, (char*)m_ptr + (5 * msg_num) + sizeof(int), 5);
        return;
    }

    void ShowMsgCount()
    {
        int msg_count = MsgCount();
        std::cout << "total message: " << msg_count << std::endl;

    }


private:
    SharedMem(const SharedMem&);
    SharedMem& operator=(const SharedMem&);

    void UpdateMsgCount(int count)
    {
        *(int*)m_ptr = count;
    }

    int MsgCount()
    {
        return *(int*)m_ptr;
    }

    char* StrDup(const char* str)
    {
        size_t len = strlen(str) + 1;
        char* tmp = new char[len];
        strncpy(tmp, str, len);
        return tmp;
    }
    
    char* m_name;
    int m_fd;
    void* m_ptr;
};


#endif // ILRD_RD175_SHAREDMEMORY_HPP