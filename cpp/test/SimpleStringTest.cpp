#include <iostream>
#include "SimpleString.hpp"

using namespace ilrd;

void Foo(String s)
{
    
}

String Bla()
{
    String str("Bla");
    return str;
}

int main()
{
    using namespace ilrd;
    
    String s1("hello");
    String s2("world");
    String s3("hello");
    String empty("");
    
    String s4(s1);
    std::cout << "s4 (copy of s1): " << s4 << std::endl;
    
    String s5("initial");
    std::cout << "s5 before assignment: " << s5 << std::endl;
    s5 = s2;
    std::cout << "s5 after s5=s2: " << s5 << std::endl;
    
    s5 = s5;
    std::cout << "s5 after self assignment: " << s5 << std::endl;
    
    std::cout << s1 << " < " << s2 << ": " << (s1 < s2) << std::endl;
    std::cout << s1 << " > " << s2 << ": " << (s1 > s2) << std::endl;
    std::cout << s1 << " == " << s3 << ": " << (s1 == s3) << std::endl;
    std::cout << s1 << " == " << s2 << ": " << (s1 == s2) << std::endl;
    
    std::cout << s1 << " == \"hello\": " << (s1 == "hello") << std::endl;
    std::cout << s1 << " == \"world\": " << (s1 == "world") << std::endl;
    
    std::cout << "\"" << empty << "\" < " << s1 << ": " << (empty < s1) << std::endl;
    std::cout << "\"" << empty << "\" == \"\": " << (empty == "") << std::endl;
    
    std::cout << s1 << ".Length(): " << s1.Length() << std::endl;
    std::cout << s1 << ".Cstr(): " << s1.Cstr() << std::endl;
    std::cout << "empty.Length(): " << empty.Length() << std::endl;
    
    String s6("a");
    String s7("b");
    String s8("c");
    std::cout << "Before chain assignment - s6: " << s6 << ", s7: " << s7 << ", s8: " << s8 << std::endl;
    s6 = s7 = s8;
    std::cout << "After s6=s7=s8 - s6: " << s6 << ", s7: " << s7 << ", s8: " << s8 << std::endl;
    
    String abc("abc");
    String abd("abd");
    String ab("ab");
    std::cout << abc << " < " << abd << ": " << (abc < abd) << std::endl;
    std::cout << abc << " > " << ab << ": " << (abc > ab) << std::endl;
    std::cout << ab << " < " << abc << ": " << (ab < abc) << std::endl;
    
    String a("a");
    String z("z");
    std::cout << a << " < " << z << ": " << (a < z) << std::endl;
    std::cout << z << " > " << a << ": " << (z > a) << std::endl;
    std::cout << a << " == " << a << ": " << (a == a) << std::endl;
    
    return 0;
}