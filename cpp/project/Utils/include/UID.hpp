#ifndef ILRD_RD175_UID_HPP
#define ILRD_RD175_UID_HPP

#include <ctime>
#include <cstdlib>
#include <unistd.h>
#include <pthread.h>

namespace ilrd
{

class UID
{
public:
    inline UID();
    inline explicit UID(size_t uid);

    inline size_t GetUID() const;
    inline size_t GetSize() const;
    inline char* ToBuffer(char* p_buffer);
    inline char* FromBuffer(char* p_buffer);
    
private:
    inline size_t GenerateUid();
    size_t m_uid;
};


inline UID::UID(size_t uid) : m_uid(uid)
{}

UID::UID() : m_uid(UID::GenerateUid())
{

}

size_t UID::GetUID() const
{
    return m_uid;
}

size_t UID::GenerateUid()
{
    size_t uid = 0;

    uid ^= static_cast<size_t>(::time(NULL));
    uid ^= static_cast<size_t>(::getpid()) << 16;
    uid ^= static_cast<size_t>(::pthread_self()) << 32;
    uid ^= static_cast<size_t>(::rand());

    return uid;
}

inline size_t UID::GetSize() const
{
    return sizeof(m_uid);
}

inline char* UID::ToBuffer(char* p_buffer)
{
    *(size_t*)p_buffer = m_uid;
    p_buffer += sizeof(size_t);
    return p_buffer;
}

inline char* UID::FromBuffer(char* p_buffer)
{
    m_uid = *(size_t*)p_buffer;
    p_buffer += sizeof(size_t);
    return p_buffer;
}


} // namespace ilrd

#endif // ILRD_RD175_UID_HPP