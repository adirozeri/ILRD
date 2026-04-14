#ifndef ILRD175_SHAPE_HPP
#define ILRD175_SHAPE_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

namespace ilrd
{
// ==================== classes ====================
// ==================== base ====================
class Shape
{
public:
    virtual void Draw() throw() =0;
    inline virtual void Move(int dx) throw();
    inline virtual ~Shape() throw();
protected:
    inline Shape();    
    void Print(const char* str_) throw();
private:
    int m_offset;
};


// ==================== derivitives ====================
class Line : public Shape
{
public:
    inline void Draw() throw();
};
class Circle : public Shape
{
public:
    inline void Draw() throw();
};
class Rectangle : public Shape
{
public:
    inline void Draw() throw();
};
class Square : public Shape
{
public:
    inline void Draw() throw();
};


// ==================== implemetation ====================
// ==================== Base ====================

Shape::Shape() : m_offset(0) {}

Shape::~Shape() throw(){}

void Shape::Move(int dx) throw()
{
    m_offset = dx;
}

// ==================== Derivitives ====================

void Line::Draw() throw()       {Shape::Print("Line");}
void Circle::Draw() throw()     {Shape::Print("Circle");}
void Rectangle::Draw() throw()  {Shape::Print("Rectangle");}
void Square::Draw() throw()     {Shape::Print("Square");}

} // namespace ilrd
#endif // ILRD175_SHAPE_HPP




