#ifndef ILRD_RD175_PLUGIN_HPP
#define ILRD_RD175_PLUGIN_HPP

#include "Handleton.hpp"
#include <iostream>

namespace ilrd
{

class Plugin
{
public:
    void Print()
    {
        std::cout << "address: " << this << std::endl;
    }

private:
    friend class Handleton<Plugin>;
    Plugin() {}
};

} /* namespace ilrd */

#endif /* ILRD_RD175_PLUGIN_HPP */
