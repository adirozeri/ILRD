#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include "BitArray.hpp"
using namespace ilrd;

int main()
{  
    BitArray b1;
    BitArray b2;
    
    b1[0]=1;
    std::cout << b2[0] << std::endl;
    b2 = b1;

    std::cout << b2[0] << std::endl;
    if(b1[0])
    {
        std::cout << "Good" << std::endl;
    }
    if(b2[0])
    {
        std::cout << "Good" << std::endl;
    }
    b2[0] = 0;
    std::cout << b2[0] << std::endl;
    b2[0] = true;
    std::cout << b2[0] << std::endl;
    return 0;
}
