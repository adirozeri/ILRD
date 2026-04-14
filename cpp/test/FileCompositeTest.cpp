#include <cstdlib>
#include <ctime>

#include <sstream>
#include "FileComposite.hpp"

using namespace ilrd;
int main()
{
    std::srand(std::time(0));

    const size_t COUNT = 30;
    std::ostringstream name;

    File** files = new File*[COUNT];
    for (size_t i = 0; i < COUNT; ++i)
    {
        std::ostringstream name;
        name << "file" << i;
        files[i] = new File(name.str().c_str());
    }

    Directory** dirs = new Directory*[COUNT];
    for (size_t i = 0; i < COUNT; ++i)
    {
        std::ostringstream name;
        name << "Directory_" << i;
        dirs[i] = new Directory(name.str().c_str());
    }



    size_t i = 0;
    size_t j = 1;
    
    Directory* curr_dir = dirs[0];
    while (j < COUNT)
    {
        int rand = std::rand() % 7;

        // size_t rand = i % 7;
        if ((i < COUNT) && (rand == 1 || rand == 3 || rand == 6))
        {
            curr_dir->Add(files[i]);
            ++i;
        }
        if (rand == 5)
        {
            curr_dir->Add(dirs[j]);
            ++j;
        }
        else
        {
            int r = std::rand() % (j);
            curr_dir = dirs[r];
        
        }
    }
    
    dirs[0]->Print();

    std::cout << "-----------------------" << std::endl;

    Directory* clone_dir = dirs[0]->Clone();

    clone_dir->Print();

    for (size_t i = 0; i < COUNT; ++i)
    {
        delete files[i];
    }

    for (size_t i = 0; i < COUNT; ++i)
    {
        delete dirs[i];
    }
    
    delete[] files;
    delete[] dirs;
    delete clone_dir;
    return 0;
}

