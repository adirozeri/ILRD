#ifndef ILRD_RD175_COMPLEX_HPP
#define ILRD_RD175_COMPLEX_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <ostream> 
#include <istream> 

namespace ilrd
{

class Complex
{
public:
    Complex(float r_ = 0, float i_ = 0);
    Complex(const Complex& c_);
    ~Complex();
    Complex& operator=(const Complex& rhs_);
    
    inline void SetReal(float value_);
    inline void SetIm(float value_);
    inline float GetReal() const;
    inline float GetIm() const;
    
    Complex& operator+=(const Complex& rhs_);
    Complex& operator-=(const Complex& rhs_);
    Complex& operator*=(const Complex& rhs_);
    Complex& operator/=(const Complex& rhs_);

private:
    float m_real;
    float m_im;
};

Complex operator+(const Complex& lhs_, const Complex& rhs_);
Complex operator-(const Complex& lhs_, const Complex& rhs_);
Complex operator*(const Complex& lhs_, const Complex& rhs_);
Complex operator/(const Complex& lhs_, const Complex& rhs_);
Complex& Plus(Complex& lhs_, const Complex& rhs_);

bool operator==(const Complex& lhs_, const Complex& rhs_);
bool operator!=(const Complex& lhs_, const Complex& rhs_);

std::ostream& operator<<(std::ostream& os, const Complex& s);
std::istream& operator>>(std::istream& is_, Complex& c_);

float Complex::GetReal() const
{
    return m_real;
}

float Complex::GetIm() const
{
    return m_im;
}

void Complex::SetReal(float value_)
{
    m_real = value_;
}

void Complex::SetIm(float value_)
{
    m_im = value_;
}

}/* namespace ilrd */
#endif