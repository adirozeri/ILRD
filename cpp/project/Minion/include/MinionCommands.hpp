#ifndef ILRD_RD175_MINIONCOMMANDS_HPP
#define ILRD_RD175_MINIONCOMMANDS_HPP

#include <functional>
#include <memory>
#include "MasterProxy.hpp"
#include "ICommand.hpp"

namespace ilrd
{

class MinionReadCommand : public ICommand
{
public:
    explicit MinionReadCommand(std::shared_ptr<MasterProxy> master_proxy);
    std::unique_ptr<WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> key_args);

private:
    std::shared_ptr<MasterProxy> m_master_proxy;
};



class MinionWriteCommand : public ICommand
{
public:
    explicit MinionWriteCommand(std::shared_ptr<MasterProxy> master_proxy);
    std::unique_ptr<WaitForResponseParams> Execute(std::shared_ptr<IKeyArgs> key_args);

private:
    std::shared_ptr<MasterProxy> m_master_proxy;
};

} // namespace ilrd

#endif // ILRD_RD175_MINIONCOMMANDS_HPP