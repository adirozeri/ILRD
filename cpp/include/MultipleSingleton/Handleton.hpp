#ifndef __HANDLETON_MODERN_HPP__
#define __HANDLETON_MODERN_HPP__

#ifdef I_AM_THE_HANDLETON_IMPLEMENTER

#include <cstdlib>
#include <memory>
#include <mutex>
#include <atomic>

namespace ilrd
{

typedef unsigned char BYTE;

// T must have default private Ctor, in addition to having Handleton<T> as friend.
template<class T>
class Handleton
{
public:
    static T* GetInstance();

	Handleton() = delete;
    Handleton(const Handleton&) = delete;
    Handleton& operator=(const Handleton&) = delete;

private:
    static void Cleanup();

    static std::atomic<T*> m_objectPtr;
    static std::mutex m_mutex;
    static bool m_isInitialized;
};
template <class T>
bool Handleton<T>::m_isInitialized = false;

template<class T>
std::atomic<T*> Handleton<T>::m_objectPtr = nullptr;

template<class T>
std::mutex Handleton<T>::m_mutex;

template <class T>
T* Handleton<T>::GetInstance()
{
    std::unique_lock<std::mutex> unique_lock(m_mutex);
    if(nullptr == m_objectPtr)
    {
        m_objectPtr = new T;

        std::atexit(&Cleanup);
    }

    return m_objectPtr;
}

template<class T>
void Handleton<T>::Cleanup()
{
    T* temp = m_objectPtr;

    m_objectPtr = reinterpret_cast<T*>(0xdeadbeef);

    delete temp;
}

// Help the user with class instatiation syntax:
#define INSTANTIATE_HANDLETON(T) template class ilrd::Handleton<T>; 

} //namespace ilrd

#else

namespace ilrd
{

template<class T> 
class Handleton 
{
public:
	Handleton() = delete;
    Handleton(const Handleton&) = delete;
    Handleton& operator=(const Handleton&) = delete;

	static T *GetInstance();
};

} // ilrd

#endif // I_AM_THE_HANDLETON_IMPLEMENTER

#endif // __HANDLETON_MODERN_HPP__