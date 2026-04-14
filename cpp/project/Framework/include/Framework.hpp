#ifndef ILRD_RD175_PROJECT_HPP
#define ILRD_RD175_PROJECT_HPP

#include <iostream>
#include <memory>
#include <map>
#include <functional>

#include "Reactor.hpp"
#include "DLLLoader.hpp"
#include "DirMonitor.hpp"
#include "Singleton.hpp"
#include "Factory.hpp"
#include "AsyncInjection.hpp"
#include "LinuxFdListener.hpp"
#include "IListener.hpp"

#include "ICommand.hpp"
#include "InputMediator.hpp"
#include "FrameworkTask.hpp"

namespace ilrd
{
class Framework
{
public:
    Framework(  const std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>>& input_proxy_map,
                const std::map<int/*key*/,std::shared_ptr<ICommand>(*)()>& command_creators,
                const std::string& plugins_folder_path_name);

    void Run();
private:
    Reactor m_reactor;
    InputMediator m_input_mediator;
    DllLoader m_pluggin_loader;
    DirMonitor m_pluggin_monitor;   
};


} // namespace ilrd

#endif // ILRD_RD175_PROJECT_HPP