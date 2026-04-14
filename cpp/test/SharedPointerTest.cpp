#include <iostream>
#include "SharedPointer.hpp"
using namespace ilrd;

struct Base { int value; };
struct Derived : public Base {};

int main()
{
    SharedPointer<int> sp1(new int(42));
    SharedPointer<int> sp2(sp1);
    SharedPointer<int> sp3(new int(7));

    std::cout << *sp1 << std::endl; // 42
    std::cout << *sp2 << std::endl; //42

    sp3 = sp1; 
    std::cout << *sp3 << std::endl; //42

    sp1 = sp1; 
    std::cout << *sp1 << std::endl; //42

    SharedPointer<Base> sp4(new Base());
    sp4->value = 10;
    std::cout << sp4->value << std::endl; //10

    SharedPointer<Derived> sp5(new Derived());
    sp5->value = 99;
    SharedPointer<Base> sp6(sp5);
    std::cout << sp6->value << std::endl; //99

    SharedPointer<Base> sp7(new Base());
    sp7 = sp5; 
    std::cout << sp7->value << std::endl;//99

    return 0;
}