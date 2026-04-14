#include "Plugin.hpp"
#include "Handleton.hpp"

namespace ilrd
{

extern "C"
{
    void PrintFromLib()
    {
        Handleton<Plugin>::GetInstance()->Print();
    }
}

} /* namespace ilrd */