#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include "FrameworkTask.hpp"
#include "AsyncInjection.hpp"
#include "Singleton.hpp"
#include "Logger.hpp"
namespace ilrd
{
FrameworkTask::FrameworkTask(std::shared_ptr<IKeyArgs> key_args) : m_key_args(key_args) 
{

}

ThreadPool::priority_t FrameworkTask::GetPriority() const 
{
    return 1;
}

void FrameworkTask::Execute()
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[FrameworkTask::Execute] Start. Aquiring command from factory for key: " + std::to_string(m_key_args->GetKey()));
    std::shared_ptr<ICommand> p = Singleton<Factory<ICommand, int>>::GetInstance()->Create(m_key_args->GetKey());
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[FrameworkTask::Execute] Executing command with key: " + std::to_string(m_key_args->GetKey()));
    std::unique_ptr<ICommand::WaitForResponseParams> a_i_p = p->Execute(m_key_args);
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[FrameworkTask::Execute] Command execution completed for key: " + std::to_string(m_key_args->GetKey()) + "Setting up AsyncInjection if needed");
    if (a_i_p)
    {
        Singleton<Logger>::GetInstance()->Log(Message::INFO, "[FrameworkTask::Execute] Command returned WaitForResponseParams, creating AsyncInjection with time interval: " + std::to_string(a_i_p->time_interval.count()) + " milliseconds");
        new AsyncInjection(a_i_p->action, a_i_p->time_interval);
    }
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[FrameworkTask::Execute] Done. key: " + std::to_string(m_key_args->GetKey()));
}
} // namespace ilrd
