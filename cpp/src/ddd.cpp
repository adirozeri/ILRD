#include <iostream>

class Wrapper2;

class Wrapper1
{
public:
    explicit Wrapper1(int val=0) : m_val(val) {std::cout << "W1ctor" << std::endl;}
    Wrapper1(const Wrapper2& other);
    int m_val;
};

class Wrapper2
{
public:
    explicit Wrapper2(int val=0) : m_val(val) {std::cout << "w2ctor" << std::endl;}
    Wrapper2(const Wrapper1& other);
    int m_val;
};

Wrapper1::Wrapper1(const Wrapper2& other) : m_val(other.m_val) {std::cout << "ccw1" << std::endl;}
Wrapper2::Wrapper2(const Wrapper1& other) : m_val(other.m_val) {std::cout << "ccw2" << std::endl;}

bool operator==(const Wrapper1& lhs, const Wrapper1& rhs)
{
    return lhs.m_val == rhs.m_val;
}

// bool operator==(const Wrapper2& lhs, const Wrapper2& rhs)
// {
//     return lhs.m_val == rhs.m_val;
// }

int main()
{
    Wrapper1 w1(5);
    Wrapper2 w2(5);
std::cout << "ddddddddddddddd" << std::endl;
    /*
     * ambiguous: both overloads are viable
     * w2 could convert to Wrapper1, or w1 could convert to Wrapper2
     * compiler cannot decide - compilation error
     */
    w2 == w1;

    return 0;
}