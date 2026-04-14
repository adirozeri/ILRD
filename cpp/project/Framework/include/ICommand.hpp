#ifndef ILRD_RD175_ICOMMAND_HPP
#define ILRD_RD175_ICOMMAND_HPP

#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include <functional>
#include <memory>
#include <chrono>


namespace ilrd
{
static const bool STOP_POLLING = true;
static const bool KEEP_POLLING = false;

class IKeyArgs;

class ICommand
{
public:
    struct WaitForResponseParams
    {
        std::function<bool()> action;
        std::chrono::milliseconds time_interval;
    };
    
    virtual std::unique_ptr<WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> key_args) = 0;
    virtual ~ICommand(){}
};

} // namespace ilrd

#endif // ILRD_RD175_ICOMMAND_HPP