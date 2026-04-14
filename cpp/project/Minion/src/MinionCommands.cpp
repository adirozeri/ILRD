#include <memory>
#include <functional>

#include "ICommand.hpp"
#include "MinionCommands.hpp"
#include "MinionArgs.hpp"
#include "MinionStorageManager.hpp"
#include "Singleton.hpp"

#include "MasterProxy.hpp"
#include "Logger.hpp"

#include <string>
namespace ilrd
{
MinionReadCommand::MinionReadCommand(std::shared_ptr<MasterProxy> master_proxy)
    : m_master_proxy(master_proxy)
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionReadCommand::MinionReadCommand] MinionReadCommand created");
}

std::unique_ptr<ICommand::WaitForResponseParams> MinionReadCommand::Execute(std::shared_ptr<IKeyArgs> key_args)
{
    std::shared_ptr<MinionReadArgs> read_args = std::static_pointer_cast<MinionReadArgs>(key_args);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionReadCommand::Execute] called with UID " + std::to_string(read_args->GetUID().GetUID()) + ", offset " + std::to_string(read_args->GetOffset()) + ", length " + std::to_string(read_args->GetLength()));

    char* read_data = Singleton<StorageManager>::GetInstance()->Read(read_args->GetOffset(),read_args->GetLength());
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionReadCommand::Execute] Read data from StorageManager for UID " + std::to_string(read_args->GetUID().GetUID()) + ", offset " + std::to_string(read_args->GetOffset()) + ", length " + std::to_string(read_args->GetLength()));

    m_master_proxy->SendReadResponse(read_args->GetUID(), read_data, read_args->GetLength());
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionReadCommand::Execute] Sent read response to MasterProxy for UID " + std::to_string(read_args->GetUID().GetUID()) + ", offset " + std::to_string(read_args->GetOffset()) + ", length " + std::to_string(read_args->GetLength()));

    delete[] read_data;
    return nullptr;
}


MinionWriteCommand::MinionWriteCommand(std::shared_ptr<MasterProxy> master_proxy)
    : m_master_proxy(master_proxy)
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionWriteCommand::MinionWriteCommand] MinionWriteCommand created");
}

std::unique_ptr<ICommand::WaitForResponseParams> MinionWriteCommand::Execute(std::shared_ptr<IKeyArgs> key_args)
{
    std::shared_ptr<MinionWriteArgs> write_args =
        std::static_pointer_cast<MinionWriteArgs>(key_args);

    Singleton<StorageManager>::GetInstance()->Write(
                            write_args->GetOffset(),
                            write_args->GetLength(),
                            write_args->GetBuffer());

    m_master_proxy->SendWriteResponse(write_args->GetUID());
Singleton<Logger>::GetInstance()->Log(Message::INFO, "[MinionWriteCommand::Execute] Executed MinionWriteCommand with UID " + std::to_string(write_args->GetUID().GetUID()) + ", offset " + std::to_string(write_args->GetOffset()) + ", length " + std::to_string(write_args->GetLength()));
    return nullptr;
}

} /* namespace ilrd */