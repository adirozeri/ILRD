#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include "BitArrayPhase2.hpp"
using namespace ilrd;

int main()
{  
    BitArray<43> b1;
    BitArray<43> b2;
    std::cout << "to str " << b1.to_string() << std::endl;
    std::cout << "to str " << b2.to_string() << std::endl;
    
    b1[0]=1;
    b1[22]=1;
    
    std::cout << "to str " << b1.to_string() << std::endl;
    
    b2 = b1;
    std::cout << "to str " << b2.to_string() << std::endl;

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

    std::cout << "are they equal " << (b1 == b2) << std::endl;
    std::cout << "are they not  equal " << (b1 != b2) << std::endl;
    // b1.SetAll();
    // b2.SetAll();
    std::cout << "are they equal " << (b1 == b2) << std::endl;
    try
    {
        b1.Get(333);
    }
    catch (const std::out_of_range& e)
    {
        std::cerr << e.what() << "\n";
    }
    std::cout << "to str " << b1.to_string() << std::endl;
    std::cout << "count " << b1.Count() << std::endl;
    std::cout << "*******************************" << std::endl;
    b1[0]= 0;
    b1[1]= 1;
    b1[2]= 0;
    b1[3]= 1;
    b1[4] = 0;
    b1[5] = 1;
    b1[6] = 1;

    
    std::cout << b1[2] << "^" << b1[0] <<"=";
    b1[2]^=b1[0];
    std::cout << b1[2] << std::endl;

    std::cout << b1[3] << "^" << b1[0] <<"=";
    
    b1[3]^=b1[0];
    std::cout << b1[3] << std::endl;
    

    std::cout << b1[4] << "^" << b1[1] <<"=";
    
    b1[4]^=b1[1];
    std::cout << b1[4] << std::endl;
    

    std::cout << b1[5] << "^" << b1[1] <<"=";
    
    b1[5]^=b1[1];
    std::cout << b1[5] << std::endl;

    std::cout << b1[6] << "|" << b1[0] << "|" << b1[1] <<"=";
    
    b1[5]|=b1[1] |= b2[0];
    std::cout << b1[6] << std::endl;


    std::cout << "to str " << b1.to_string() << std::endl;
    std::cout << "count " << b1.Count() << std::endl;



    std::cout << b1.to_string() << std::endl;
    b1.FlipAll();
    std::cout << b1.to_string() << std::endl;

    std::cout << "**********************" << std::endl;
    BitArray<24> a;
    BitArray<24> b;
    for (size_t i = 0; i <8; i++)
    {
        b.Set(i);

    }
    a.SetAll();
    
    
    for (size_t i = 0; i < 9; i++)
    {
        std::cout << "a[" << i << "] = " << a[i] << std::endl;

    }
    for (size_t i = 0; i < 9; i++)
    {
        std::cout << "b[" << i << "] = " << b[i] << std::endl;

    }
    
    bool aaa = (a==b);
    std::cout << "aaa = " << aaa << std::endl;
    a[0]=0;
    b[0]=0;
    a[1]=0;
    b[1]=1;
    a[2]=1;
    b[2]=0;
    a[3]=1;
    b[3]=1;
    std::cout << a.to_string() << std::endl;
    std::cout << b.to_string() << std::endl;
    a ^= b;
    std::cout << "***********************************" << std::endl;

    BitArray<20> r;
    r.SetAll();
    std::cout << "r = " << r.to_string()  << std::endl;
    r <<= 9;
    std::cout << "r = " << r.to_string()  << std::endl;
    return 0;
}