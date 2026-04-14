#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include "Framework.hpp"
#include "Logger.hpp"
#include "Singleton.hpp"

namespace ilrd
{
Framework::Framework(  const std::map<IListener::ModeAndFd, std::shared_ptr<IInputProxy>>& input_proxy_map,
                const std::map<int,std::shared_ptr<ICommand>(*)()>& command_creators,
                const std::string& plugins_folder_path_name)

                :m_pluggin_monitor(DirMonitor(plugins_folder_path_name)),
                m_input_mediator(InputMediator(input_proxy_map)),
                m_reactor(new LinuxFdListener)
{
    std::cout << "FRAMEWORK STARTED" << std::endl;
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Framework::Framework] Framework created with plugins folder: " + plugins_folder_path_name);
    
    for (auto iter : input_proxy_map)
    {
        IListener::Mode mode = iter.first.first;
        int fd = iter.first.second;
        m_reactor.AddFd(fd, mode, [this](int fd, IListener::Mode mode)
                    {
                        m_input_mediator.ReactorCallback(fd, mode);
                    });
                    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Framework::Framework] Registered fd " + std::to_string(fd) + " with mode " + std::to_string(mode) + " to reactor");
    std::cout << "for (auto iter : input_proxy_map) passed" << std::endl;
        
    }

    // for every know KeyArgs that can be returened bu inputproxy need to know the correct 
    // ICommand to return
    for (const auto& iter : command_creators)
    {
        Singleton<Factory<ICommand, int>>::GetInstance()->Add(iter.first, iter.second );
        Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Framework::Framework] Registered command creator for key " + std::to_string(iter.first) + " to command factory");
    std::cout << "const auto& iter : command_creators passed" << std::endl;

    }
    Callback<MonitorDLLEvent, DllLoader> callback(m_pluggin_loader, &DllLoader::LoadDll);
    m_pluggin_monitor.RegisterCallback_NewFileInDir(&callback);
    std::cout << "RegisterCallback_NewFileInDir passed" << std::endl;
    
    m_pluggin_monitor.Run();
    std::cout << "m_pluggin_monitor.Run passed" << std::endl;

    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Framework::Framework] Framework initialization complete");
}

void Framework::Run()
{
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Framework::Run] Framework run loop starting");
    m_reactor.Run();
    Singleton<Logger>::GetInstance()->Log(Message::INFO, "[Framework::Run] Framework run loop exited");
}
} // namespace ilrd