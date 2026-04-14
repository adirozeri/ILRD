#include <iostream>

#include "Complex.hpp"

using namespace ilrd;
void GeneralTests(void);

int main()
{
    // GeneralTests();
    Complex c1 = Complex();
    Complex c2 = Complex(1,1);
    // std::cout << "returninf by value" << std::endl;
    std::cout << "returninf by ref" << std::endl;
    for (size_t i = 0; i < 100*100000; ++i)
    {
        // c1 = c1 + c2;
        c1 = Plus(c1,c2);
    }
    std::cout << c1 << std::endl;

    return 0;
}
/* 

Implementation             | With -O    | Without -O  | Difference
---------------------------|------------|-------------|------------
operator+ (return value)   | 0.089s     | 0.235s      | baseline
Plus (return reference)    | 0.052s     | 0.151s      | ~42% faster

adir 05:09 PM ~/git/cpp  complex $ g++ -std=c++98 -pedantic-errors -Wall -Wextra -g -O -Iinclude src/Complex.cpp test/ComplexTest.cpp -o complex; time ./complex
returninf by value
1e+07+1e+07i

real	0m0.089s
user	0m0.087s
sys	0m0.001s

adir 05:09 PM ~/git/cpp  complex $ g++ -std=c++98 -pedantic-errors -Wall -Wextra -g -Iinclude src/Complex.cpp test/ComplexTest.cpp -o complex; time ./complex
returninf by value
1e+07+1e+07i

real	0m0.235s
user	0m0.233s
sys	0m0.001s

adir 05:10 PM ~/git/cpp  complex $ g++ -std=c++98 -pedantic-errors -Wall -Wextra -g -O -Iinclude src/Complex.cpp test/ComplexTest.cpp -o complex; time ./complex
returninf by ref
1e+07+1e+07i

real	0m0.052s
user	0m0.052s
sys	0m0.000s

adir 05:10 PM ~/git/cpp  complex $ g++ -std=c++98 -pedantic-errors -Wall -Wextra -g -Iinclude src/Complex.cpp test/ComplexTest.cpp -o complex; time ./complex
returninf by ref
1e+07+1e+07i

real	0m0.151s
user	0m0.151s
sys	0m0.000s


*/

void GeneralTests(void)
{
    
    Complex c2 = Complex(2,5);
    Complex c3 = Complex(3,7);

    std::cout << c2 << std::endl;
    std::cout << c3 << std::endl;
    std::cout << c3 / c2 << std::endl;

    c3 /= c2;
    std::cout << c3 << std::endl;
    std::cout << c3 / c3 << std::endl;

    Complex c = Complex(0,1);
    std::cout << "should be -1 " << c * c << std::endl;


    Complex c1 = Complex(3,-4);
    
    // std::cout << "Enter real and imaginary parts: ";
    // std::cin >> c1;
    
    // std::cout << "You entered: " << c1 << std::endl;
    c = Complex(0,0);
    int size = 10;
    for (int i = 0; i < size; ++i)
    {
        c += c1;
        
    }
    std::cout << c << std::endl;
    std::cout << c1 * size << std::endl;

    c = Complex();
    for (int i = 0; i < size; ++i)
    {
        c -= c1;
        
    }
    std::cout << c << std::endl;
    std::cout << c1 * -1 * size << std::endl;

    Complex a = Complex(2,2);
    Complex b = Complex(2,-2);
    if (a == b)
    {
        std::cout << "wrong" << std::endl;
    }
    else
    {
        std::cout << "right" << std::endl;
    }

    if (a != b)
    {
        std::cout << "right" << std::endl;
    }
    else
    {
        std::cout << "wrong" << std::endl;
    }

    Complex f1, f2, f3;
    f2 = Complex(1,1);
    f3 = f2 + f2;

    std::cout << f1 << " " << f2 << " " << f3 << std::endl;

    f1 = f2 =f3;
    std::cout << f1 << " " << f2 << " " << f3 << std::endl;
 
 
}