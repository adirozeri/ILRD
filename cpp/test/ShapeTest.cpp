#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include "Shape.hpp"
using namespace ilrd;

int main()
{

    Shape* shapes[4];
    shapes[0] = new Line();
    shapes[1] = new Circle();
    shapes[2] = new Rectangle();
    shapes[3] = new Square();

    for (int i = 0; i < 4; i++)
    {
        shapes[i]->Draw();
        
    }
    for (int i = 0; i < 4; i++)
    {
        shapes[i]->Move(i);
        
    }

    for (int i = 0; i < 4; i++)
    {
        shapes[i]->Draw();
        
    }
    

    for (int i = 0; i < 4; i++)
    {
        delete shapes[i];
    }
    
    return 0;
    
}
