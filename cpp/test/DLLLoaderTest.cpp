#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include "DLLLoader.hpp"
#include "DirMonitor.hpp"

using namespace ilrd;
// Usage example:
int main()
{

    DllLoader loader;

    // - For the test, create a "SomeFolder" directory near the executable.
    //   At runtime, and manually throw new .so files in there and make sure the callback is called 
    //   and the .so is loaded.
    DirMonitor monitor("/home/adir/git/cpp/not_to_git/folder_to_monitor");
    
    Callback<MonitorDLLEvent, DllLoader> callback(loader, &DllLoader::LoadDll);
    monitor.RegisterCallback_NewFileInDir(&callback);
    monitor.Run();
    
    // Wait for manually throwing of .so file into ./SomeFolder, don't exit:
    sleep(50000);

    return 0;
}