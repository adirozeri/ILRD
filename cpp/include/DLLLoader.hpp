#ifndef ILRD_RD175_DLLLOADER_HPP
#define ILRD_RD175_DLLLOADER_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include <dlfcn.h>

namespace ilrd
{
// dll_loader.h
class DllLoader 
{
public:
    // Loads a dll in explicit linking. 
    // (Only loads - use dlopen(). No need to call any function inside the dll.)
    void LoadDll(const std::string& file_path_name)
    {
        void* handle = NULL;
        handle = dlopen(file_path_name.c_str(), RTLD_LAZY);
        if (NULL == handle)
        {
            std::cout << "Error loading file: " << file_path_name << std::endl;
            return;
        }

        std::cout << "DLL Loaded:" << file_path_name << std::endl;
        dlclose(handle);
    }
};

} // namespace ilrd

#endif // ILRD_RD175_DLLLOADER_HPP


// g++ -std=c++23 -I./include DLLLoader.cpp DirMonitor.cpp -o FullDLLLoader && ./FullDLLLoader