#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>
#include <vector>

#include "Shape.hpp"

namespace ilrd
{


void Shape::Print(const char* str_) throw()
{
    std::cout << str_ << " : " << m_offset << std::endl; 
}

} // namespace ilrd