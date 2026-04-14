#ifndef ILRD_RD175_DISPATCHER_HPP
#define ILRD_RD175_DISPATCHER_HPP


#include <unordered_set>

namespace ilrd
{
template <typename Event>
class Dispatcher;

template<typename Event> 
class ACallback
{
public:
    ACallback();

    virtual ~ACallback();

    virtual void Notify(const Event& event) = 0;
    virtual void NotifyDeath();

    void SetDispatcher(Dispatcher<Event>* dispatcher);

private:
    Dispatcher<Event>* m_dispatcher;
};

template<typename Event, typename Observer>
class Callback : public ACallback<Event>
{
public:
    using NotifyFunc = void (Observer::*)(const Event&);
    using NotifyDeathFunc =  void (Observer::*)();
    
    Callback(Observer& obs_, NotifyFunc on_event, NotifyDeathFunc on_death = nullptr);

private:
    virtual void Notify(const Event& event);
    virtual void NotifyDeath();

    Observer& m_observer;
    NotifyFunc m_onEvent;
    NotifyDeathFunc m_onDeath;
};

template<typename Event>
class Dispatcher
{
public:
    ~Dispatcher();
    void Subscribe(ACallback<Event>* callback);
    void Unsubscribe(ACallback<Event>* callback);
    void Broadcast(const Event& event);

private:
    std::unordered_set<ACallback<Event>*> m_callbacks;
};

//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      ACallback                                   ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
template<typename Event> 
ACallback<Event>::ACallback()
    : m_dispatcher(nullptr)
{
    
}

template<typename Event> 
ACallback<Event>::~ACallback()
{
    if (m_dispatcher)
    {
        m_dispatcher->Unsubscribe(this);
    }
}

template<typename Event> 
void ACallback<Event>::NotifyDeath()
{
    m_dispatcher = nullptr;
}

template<typename Event> 
void ACallback<Event>::SetDispatcher(Dispatcher<Event>* dispatcher)
{
    m_dispatcher = dispatcher;
}
//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      Callback                                    ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
template<typename Event, typename Observer>
Callback<Event,Observer>::Callback(Observer& obs_, NotifyFunc on_event, NotifyDeathFunc on_death)
    : m_observer(obs_), m_onEvent(on_event), m_onDeath(on_death)
{

}
template<typename Event, typename Observer>
void Callback<Event,Observer>::Notify(const Event& event)
{
    (m_observer.*m_onEvent)(event);
}

template<typename Event, typename Observer>
void Callback<Event,Observer>::NotifyDeath()
{
    ACallback<Event>::NotifyDeath();
    
    if (m_onDeath)
    {
        (m_observer.*m_onDeath)();
    }

}

//╔══════════════════════════════════════════════════════════════════════════════════╗
//║                                      Dispatcher                                  ║
//╚══════════════════════════════════════════════════════════════════════════════════╝
template<typename Event>
Dispatcher<Event>::~Dispatcher()
{
    for (auto it = m_callbacks.begin(); it != m_callbacks.end(); ++it)
    {
        (*it)->NotifyDeath();
    }
}

template<typename Event>
void Dispatcher<Event>::Subscribe(ACallback<Event>* callback)
{
    m_callbacks.insert(callback);
    callback->SetDispatcher(this);
}

template<typename Event>
void Dispatcher<Event>::Unsubscribe(ACallback<Event>* callback)
{
    m_callbacks.erase(callback);
    callback->SetDispatcher(nullptr);
}

template<typename Event>
void Dispatcher<Event>::Broadcast(const Event& event)
{
    std::unordered_set<ACallback<Event>*> callbacks_copy = m_callbacks;

    for (auto it = callbacks_copy.begin(); it != callbacks_copy.end(); ++it)
    {
        (*it)->Notify(event);
    }
}


} // namespace ilrd

#endif // ILRD_RD175_DISPATCHER_HPP