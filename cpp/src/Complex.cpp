
#include "Complex.hpp"
namespace ilrd
{
Complex::Complex(float r_, float i_): m_real(r_), m_im(i_)
{

}

Complex::Complex(const Complex& other_): m_real(other_.m_real), m_im(other_.m_im)
{

}

Complex::~Complex()
{

}

std::ostream& operator<<(std::ostream& os_, const Complex& c_)
{   
    os_ << c_.GetReal();
    if (!c_.GetIm())
    {
        return os_;
    }
    if (c_.GetIm() < 0)
    {
        os_ << c_.GetIm() << "i" ;
    }
    else
    {
        os_ << "+" << c_.GetIm() << "i" ;
    }
    return os_;
}

std::istream& operator>>(std::istream& is_, Complex& c_)
{
    int real = 0;
    int im = 0;
    is_ >> real >> im;
    c_.SetReal(real);
    c_.SetIm(im);
    return is_;
}

Complex& Complex::operator=(const Complex& rhs_)
{
    SetReal(rhs_.m_real);
    SetIm(rhs_.m_im);

    return *this;
}

Complex& Complex::operator+=(const Complex& rhs_)
{
    m_real += rhs_.m_real;
    m_im += rhs_.m_im;
    return *this;
}

Complex operator+(const Complex& lhs_, const Complex& rhs_)
{
    Complex tmp = lhs_;
    return tmp += rhs_;
}

Complex& Plus(Complex& lhs_, const Complex& rhs_)
{
    lhs_ += rhs_;
    return lhs_;
}

Complex& Complex::operator-=(const Complex& rhs_)
{
    m_real -= rhs_.m_real;
    m_im -= rhs_.m_im;
    return *this;
}

Complex operator-(const Complex& lhs_, const Complex& rhs_)
{
    Complex tmp = lhs_;
    return tmp -= rhs_; 
}

Complex& Complex::operator*=(const Complex& rhs_)
{
    float new_real = m_real * rhs_.m_real - m_im * rhs_.m_im;
    float new_imag = m_real * rhs_.m_im + m_im * rhs_.m_real;
    
    m_real = new_real;
    m_im = new_imag;
    
    return *this;
}

Complex operator*(const Complex& lhs_, const Complex& rhs_)
{
    Complex tmp = lhs_;
    return tmp *= rhs_;
}

Complex& Complex::operator/=(const Complex& rhs_)
{
    float denominator = rhs_.m_real * rhs_.m_real + rhs_.m_im * rhs_.m_im;
    float new_real = m_real * rhs_.m_real + m_im * rhs_.m_im;
    float new_imag = m_im * rhs_.m_real - m_real * rhs_.m_im;
    
    m_real = new_real / denominator;
    m_im = new_imag / denominator;

    return *this;
}

Complex operator/(const Complex& lhs_, const Complex& rhs_)
{
    Complex tmp = lhs_;
    return tmp /= rhs_;
}

bool operator==(const Complex& lhs_, const Complex& rhs_)
{
    return lhs_.GetReal() == rhs_.GetReal() &&
           lhs_.GetIm() == rhs_.GetIm();
}
bool operator!=(const Complex& lhs_, const Complex& rhs_)
{
    return !(lhs_ == rhs_);
}

} // namespace ilrd
