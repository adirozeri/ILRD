#include <cstring> /* strcpy */
#include <iostream>
#include <cassert> /*  assert  */

#include "RCString.hpp"

namespace ilrd
{

char* DupChar(const char* src_)
{
    assert(src_);

    size_t other_size = strlen(src_) + 1;
    char* temp = new char[other_size];
    memcpy(temp, src_, other_size);
    return temp;
}

void RCString::AddMe(const RCString& other)
{
    m_cstr = other.m_cstr;
    m_ref_count = other.m_ref_count;
    ++(*m_ref_count);
}

void RCString::RemoveMe()
{
    --(*m_ref_count);
    bool curr_is_last_one = (*m_ref_count == 0);
    
    if (curr_is_last_one)
    {
        delete[] m_cstr;
        delete m_ref_count;
        m_cstr = NULL;
        m_ref_count = NULL;
    }
}

RCString::RCString(const char* str_) : m_ref_count(new size_t(1)), m_cstr(DupChar(str_)) {}

RCString::RCString(const RCString& other)
{
    AddMe(other);
}

RCString::~RCString()
{
    RemoveMe();
}

RCString& RCString::operator=(const RCString& other)
{
    if (this != &other)
    {
        RemoveMe();
        AddMe(other);
    }
    return *this;
}

char& RCString::operator[](size_t index)
{
    RCString new_rcstring = m_cstr;
    RemoveMe();
    AddMe(new_rcstring);
    
    return *(m_cstr + index);
}


std::ostream& operator<<(std::ostream& os_, const RCString& s_)
{   
    os_ << s_.ToCstr() << " count : " << s_.GetRef();
    
    return os_;
}

} /* namespace ilrd */

    