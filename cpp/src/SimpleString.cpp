#include <cstring> /* strcpy */
#include <iostream>
#include <cassert> /*  assert  */

#include "SimpleString.hpp"

namespace ilrd
{

char* DuplicateString(const char* src_)
{
    assert(src_);

    size_t other_size = strlen(src_) + 1;
    char* temp = new char[other_size];
    memcpy(temp, src_, other_size);
    return temp;
}

String::String(const char* cstr_): m_cstr(DuplicateString(cstr_))
{
    assert(cstr_);
}

String::~String()
{
    delete[] m_cstr;
}

String::String(const String& other_):m_cstr(DuplicateString(other_.m_cstr))
{
    
}

String& String::operator=(const String& s_)
{
    char* temp = DuplicateString(s_.m_cstr);
    delete[] m_cstr;
    m_cstr = temp;
        
    return *this;
}



} /* namespace ilrd */



    


