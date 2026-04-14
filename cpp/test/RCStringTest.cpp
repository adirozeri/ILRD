#include <iostream>
#include "RCString.hpp"

using namespace ilrd;
using namespace std;

void BasicCtorTest(void)
{
    RCString s1 = "aaaa";
    RCString s2("bbbb");
    RCString s3;
    
    cout << "s1: " << s1 << endl;
    cout << "s2: " << s2 << endl;
    cout << "s3: " << s3 << endl;
    cout << endl;
}

void CopyCtorTest(void)
{
    RCString s1 = "aaaa";
    RCString s2(s1);
    RCString s3(s2);
    
    cout << "s1: " << s1 << endl;
    cout << "s2: " << s2 << endl;
    cout << "s3: " << s3 << endl;
    cout << "all should have ref count 3" << endl;
    cout << endl;
}

void AssignmentOperatorTest(void)
{
    cout << "assignment operator test:" << endl;
    RCString s1 = "aaaa";
    RCString s2("bbb");
    RCString s3("ccc");
    RCString s4("ddd");
    
    cout << "before:" << endl;
    cout << "s1: " << s1 << endl;
    cout << "s2: " << s2 << endl;
    cout << "s3: " << s3 << endl;
    cout << "s4: " << s4 << endl;
    
    s2 = s1 = s3;
    s4 = s4;
    
    cout << "after:" << endl;
    cout << "s1: " << s1 << endl;
    cout << "s2: " << s2 << endl;
    cout << "s3: " << s3 << endl;
    cout << "s4: " << s4 << endl;

    cout << endl;
}
void ConstOperatorBracketTest(void)
{
    const RCString s1 ="aaaa";    

    cout << "s1: " << s1 << endl;
    s1[0];
    cout << "s1: " << s1 << endl;

    cout << endl;
}

void NonConstOperatorBracketTest(void)
{
    RCString s1 = "aaaa";
    RCString s2(s1);
    RCString s3(s1);
    
    cout << "before:" << endl;
    cout << "s1: " << s1 << endl;
    cout << "s2: " << s2 << endl;
    cout << "s3: " << s3 << endl;
    
    s2[0] = 'X';
    s3[1];

    cout << "after" << endl;
    cout << "s1: " << s1 << endl;
    cout << "s2: " << s2 << endl;
    cout << "s3: " << s3 << endl;

    s2[0] = 'Y';
    s2[1] = 'Z';
    cout << endl;
}

void ArrayTest(void)
{
    const size_t size = 5;
    RCString* arr = new RCString[size];
    RCString base("aaaa");
    
    cout << "base: " << base << endl;
    
    for(size_t i = 0; i < size; ++i)
    {
        arr[i] = base;
        cout << "base: " << base << endl;
        cout << "arr[" << i << "]: " << arr[i] << endl;
    }
    
    delete[] arr;
    cout << "base:" << base << endl;
    cout << endl;
}



int main()
{
    BasicCtorTest();
    CopyCtorTest();
    AssignmentOperatorTest();
    ConstOperatorBracketTest();
    NonConstOperatorBracketTest();
    ArrayTest();

}