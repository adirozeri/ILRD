#ifndef ILRD_RD175_SHAREDPOINTER_HPP
#define ILRD_RD175_SHAREDPOINTER_HPP

#include <cstdlib> /* size_t */

namespace ilrd
{

template <class T>
class SharedPointer
{
public:
    explicit SharedPointer(T* ptr_ = nullptr);
    ~SharedPointer() noexcept;

    SharedPointer(const SharedPointer<T>& other);
    SharedPointer<T>& operator=(const SharedPointer<T>& rhs);

    template <class U>
    SharedPointer(const SharedPointer<U>& other);
    

    template <class U>
    SharedPointer<T>& operator=(const SharedPointer<U>& rhs);

    T* operator->();
    T& operator*();

    T* GetPtr() const;
    size_t* GetRefPointer() const;

    template <class U>
    friend class SharedPointer;

private:
    void RemoveReference();
    void Swap(SharedPointer<T>& other);

    T* m_ptr;
    size_t* m_ref_count;
};

template <class T>
SharedPointer<T>::SharedPointer(T* ptr_) : m_ptr(ptr_)
{
    try
    {
        m_ref_count = new size_t(1);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        throw;
    }
    
}

template <class T>
SharedPointer<T>::~SharedPointer() noexcept
{
    RemoveReference();
}

template <class T>
SharedPointer<T>::SharedPointer(const SharedPointer<T>& other) : m_ptr(other.m_ptr), m_ref_count(other.m_ref_count)
{
    ++(*m_ref_count);
}
template <class T>
template <class U>
SharedPointer<T>::SharedPointer(const SharedPointer<U>& other) : m_ptr(other.m_ptr), m_ref_count(other.m_ref_count) 
{
    ++(*m_ref_count);
}

template <class T>
template <class U>
SharedPointer<T>& SharedPointer<T>::operator=(const SharedPointer<U>& rhs)
{
    SharedPointer<T> tmp(rhs);
    Swap(tmp);
    return *this;
}

template <class T>
SharedPointer<T>& SharedPointer<T>::operator=(const SharedPointer<T>& rhs)
{
    SharedPointer<T> tmp(rhs);
    Swap(tmp);
    return *this;
}

template <class T>
T* SharedPointer<T>::operator->()
{
    return m_ptr;
}
template <class T>
T& SharedPointer<T>::operator*()
{
    return *m_ptr;
}

template <class T>
void SharedPointer<T>::RemoveReference()
{
    if(--(*m_ref_count) == 0)
    {
        delete m_ptr;
        delete m_ref_count;
    }
}
template <class T>
T* SharedPointer<T>::GetPtr() const
{
    return m_ptr;
}

template <class T>
size_t* SharedPointer<T>::GetRefPointer() const
{
    return m_ref_count;
}

template <class T>
void SharedPointer<T>::Swap(SharedPointer<T>& other) 
{
    T* tmp_ptr = m_ptr;
    m_ptr = other.m_ptr;
    other.m_ptr = tmp_ptr;
    
    size_t* tmp_ref = m_ref_count;
    m_ref_count = other.m_ref_count;
    other.m_ref_count = tmp_ref;
}
} // namespace ilrd

#endif // ILRD_RD175_SHAREDPOINTER_HPP

