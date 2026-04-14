#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include "Factory.hpp"

using namespace ilrd;

class Animal
{
public:
    virtual void MakeSound()=0;
};
class Dog : public Animal
{
public:
    
    void MakeSound()
    {
        std::cout << "bark bark" << std::endl;
    }
};

class Cat : public Animal
{
public:
    void MakeSound()
    {
        std::cout << "mewo mewo" << std::endl;
    }
};
std::shared_ptr<Animal> CreateDog()
{
    return std::make_shared<Dog>();
}
int main() 
{
 

    Factory<Animal, std::string> animal_factory;
    animal_factory.Add("dog", CreateDog);
    animal_factory.Add("cat", CreateDog);

    std::shared_ptr<Animal> dog1 = animal_factory.Create("dog");
    std::shared_ptr<Animal> cat1 = animal_factory.Create("cat");
    dog1->MakeSound();
    cat1->MakeSound();
    
}