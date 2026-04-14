#ifndef ILRD_RD175_MINIONSTORAGEMANAGER_HPP
#define ILRD_RD175_MINIONSTORAGEMANAGER_HPP

#include <cstddef>
#include <cstring>
#include <mutex>
#include <memory>
#include <stdexcept>
#include <string>
#include <fcntl.h>
#include <unistd.h>
#include "Singleton.hpp"
#include "Logger.hpp"

namespace ilrd
{

class StorageManager
{
public:
    void Init(uint16_t port);
    char* Read(size_t offset, size_t length);
    bool Write(size_t offset, size_t length, std::shared_ptr<std::byte[]> write_data);

private:
    friend class Singleton<StorageManager>;
    StorageManager();
    static const size_t STORAGE_SIZE = 4 * 1024 * 1024;
    int m_fd;
    std::mutex m_mutex;
};

inline StorageManager::StorageManager()
    : m_fd(-1)
{}

inline void StorageManager::Init(uint16_t port)
{
    std::string filename = "minion_storage_" + std::to_string(port) + ".bin";

    m_fd = open(filename.c_str(), O_RDWR | O_CREAT, 0644);
    if (-1 == m_fd)
    {
        throw std::runtime_error("StorageManager: failed to open storage file");
    }

    if (-1 == ftruncate(m_fd, 2 * STORAGE_SIZE))
    {
        throw std::runtime_error("StorageManager: failed to size storage file");
    }

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[StorageManager::Init] opened storage file: " + filename);
}

inline char* StorageManager::Read(size_t offset, size_t length)
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[StorageManager::Read] offset=" + std::to_string(offset) +
        " length=" + std::to_string(length));

    std::lock_guard<std::mutex> lock(m_mutex);

    if (-1 == m_fd)
    {
        throw std::runtime_error("StorageManager: not initialized");
    }

    if (offset + length > 2 * STORAGE_SIZE)
    {
        Singleton<Logger>::GetInstance()->Log(Message::ERROR,
            "[StorageManager::Read] exceeds bounds offset=" +
            std::to_string(offset) + " length=" + std::to_string(length));
        throw std::out_of_range("Read exceeds storage bounds");
    }

    char* buf = new char[length];

    if (-1 == pread(m_fd, buf, length, ssize_t(offset)))
    {
        delete[] buf;
        throw std::runtime_error("StorageManager: pread failed");
    }

    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[StorageManager::Read] done offset=" + std::to_string(offset) +
        " length=" + std::to_string(length));

    return buf;
}

inline bool StorageManager::Write(size_t offset, size_t length, std::shared_ptr<std::byte[]> write_data)
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[StorageManager::Write] offset=" + std::to_string(offset) +
        " length=" + std::to_string(length));

    std::lock_guard<std::mutex> lock(m_mutex);

    if (-1 == m_fd)
    {
        throw std::runtime_error("StorageManager: not initialized");
    }

    if (offset + length > 2 * STORAGE_SIZE)
    {
        Singleton<Logger>::GetInstance()->Log(Message::ERROR,
            "[StorageManager::Write] exceeds bounds offset=" +
            std::to_string(offset) + " length=" + std::to_string(length));
        throw std::out_of_range("Write exceeds storage bounds");
    }

    if (-1 == pwrite(m_fd, write_data.get(), length, ssize_t(offset)))
    {
        Singleton<Logger>::GetInstance()->Log(Message::ERROR,
            "[StorageManager::Write] pwrite failed");
        return false;
    }

    Singleton<Logger>::GetInstance()->Log(Message::INFO,
        "[StorageManager::Write] done offset=" + std::to_string(offset) +
        " length=" + std::to_string(length));

    return true;
}

} /* namespace ilrd */

#endif /* ILRD_RD175_MINIONSTORAGEMANAGER_HPP */
