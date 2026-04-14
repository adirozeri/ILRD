#ifndef ILRD_RD175_SINGLETON_HPP
#define ILRD_RD175_SINGLETON_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include <mutex>
namespace ilrd
{
template <typename T>
class Singleton
{
public:
    static T* GetInstance()
    {
        static std::mutex s_mutex;

        if (nullptr == s_instance)
        {
            std::lock_guard<std::mutex> lock(s_mutex);
            if (nullptr == s_instance)
            {
                s_instance = new T();
                if (std::atexit(AtExit))
                {   
                    delete s_instance;
                    s_instance = nullptr;
                    throw std::runtime_error("AtExit has failed");
                }
            }

        }
        return s_instance;
    }

private:
    Singleton();

    Singleton(const Singleton&);
    Singleton& operator=(const Singleton&);
    static T* s_instance;

    static void AtExit()
    {
        delete s_instance;
        s_instance = nullptr;
    }
};

template <typename T>
T* Singleton<T>::s_instance = nullptr;


} /* namespace ilrd */

#endif // ILRD_RD175_SINGLETON_HPP