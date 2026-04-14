#include "Plugin.hpp"
#include "Handleton.hpp"
#include <dlfcn.h>
#include <iostream>

using namespace ilrd;
int main()
{
    void* handle = dlopen("./libmylib.so", RTLD_LAZY);


    typedef void (*print_func_t)();
    print_func_t PrintFromLib = reinterpret_cast<print_func_t>(
        dlsym(handle, "PrintFromLib")
    );

    std::cout << "From main: ";
    Handleton<Plugin>::GetInstance()->Print();

    std::cout << "From Plugin:  ";
    PrintFromLib();

    dlclose(handle);
    return 0;
}
// g++ -fPIC -shared -o libhandleton.so HandletonImplementer.cpp

// g++ -fPIC -shared -o libmylib.so mylib.cpp -L. -lhandleton


// g++ -o main main.cpp -L. -lhandleton -ldl

// LD_LIBRARY_PATH=. ./main