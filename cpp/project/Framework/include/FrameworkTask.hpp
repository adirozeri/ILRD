#ifndef ILRD_RD175_FRAMEWORKTASK_HPP
#define ILRD_RD175_FRAMEWORKTASK_HPP

#include <memory>
#include "ThreadPool.hpp"
#include "ICommand.hpp"
#include "Singleton.hpp"
#include "Factory.hpp"
#include "InputProxy.hpp"

namespace ilrd
{
class FrameworkTask : public ThreadPool::ITPTask
{
public:
    FrameworkTask(std::shared_ptr<IKeyArgs> key_args);
    ThreadPool::priority_t GetPriority() const;
    void Execute();

private:
    std::shared_ptr<IKeyArgs> m_key_args;
};
} // namespace ilrd

#endif // ILRD_RD175_FRAMEWORKTASK_HPP