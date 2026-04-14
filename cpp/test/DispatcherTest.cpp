#include <cstdlib> /* size_t */
#include <cstring> /* strcpy */
#include <cassert> /*  assert  */
#include <iostream>

#include "Dispatcher.hpp"
using namespace ilrd;

/* ---- Events ---- */
struct Button1Event
{
    std::string m_username;
    std::string m_password;
};

struct LoginResultEvent
{
    bool m_success;
    std::string m_username;
};

/* ---- Model: Window (GUI) ---- */
class Window
{
public:
    void OnButton1Pressed(const std::string& username, const std::string& password)
    {
        m_button1Dispatcher.Broadcast(Button1Event{username, password});
    }

    Dispatcher<Button1Event>& GetButton1Dispatcher()
    {
        return m_button1Dispatcher;
    }

private:
    Dispatcher<Button1Event> m_button1Dispatcher;
};

class Networking
{
public:
    void OnButton1Pressed(const Button1Event& event)
    {
        std::cout << "Networking: sending login request for " << event.m_username << "\n";
        m_loginResultDispatcher.Broadcast(LoginResultEvent{true, event.m_username});
    }

    Dispatcher<LoginResultEvent>& GetLoginResultDispatcher()
    {
        return m_loginResultDispatcher;
    }

private:
    Dispatcher<LoginResultEvent> m_loginResultDispatcher;
};

/* ---- Model: DB ---- */
class DB
{
public:
    void OnButton1Pressed(const Button1Event& event)
    {
        std::cout << "DB: saving login attempt for " << event.m_username << "\n";
    }
};

/* ---- Model: Algorithm ---- */
class Algorithm
{
public:
    void OnButton1Pressed(const Button1Event& event)
    {
        std::cout << "Algorithm: validating input fields for " << event.m_username << "\n";
    }

    void OnLoginResult(const LoginResultEvent& event)
    {
        std::cout << "Algorithm: post-login processing for " << event.m_username << "\n";
    }
};

/* ---- View: DisplayPanel ---- */
class DisplayPanel
{
public:
    void OnLoginResult(const LoginResultEvent& event)
    {
        if (event.m_success)
        {
            std::cout << "Display: welcome " << event.m_username << "\n";
        }
        else
        {
            std::cout << "Display: login failed\n";
        }
    }
};


int main()
{
    Window window;
    Networking networking;
    DB db;
    Algorithm algorithm;
    DisplayPanel display;

    // Callback<Button1Event, DB> dbButton1Callback(
    //     db,
    //     &DB::OnButton1Pressed
    // );
    // dbButton1Callback.Subscribe(&window.GetButton1Dispatcher());
    // window.GetButton1Dispatcher().Subscribe(dbButton1Callback)

    // Callback<Button1Event, Algorithm> algoButton1Callback(
    //     algorithm,
    //     &Algorithm::OnButton1Pressed
    // );
    // algoButton1Callback.Subscribe(&window.GetButton1Dispatcher());


    Callback<LoginResultEvent, DisplayPanel> displayLoginCallback(
        display,
        &DisplayPanel::OnLoginResult
    );
    
    networking.GetLoginResultDispatcher().Subscribe(&displayLoginCallback);
    // Callback<LoginResultEvent, Algorithm> algoLoginCallback(
    //     algorithm,
    //     &Algorithm::OnLoginResult
    // );
    // algoLoginCallback.Subscribe(&networking.GetLoginResultDispatcher());


    {
        Callback<Button1Event, Networking> netButton1Callback(networking,&Networking::OnButton1Pressed);
        // netButton1Callback.Subscribe(&window.GetButton1Dispatcher());
        window.GetButton1Dispatcher().Subscribe(&netButton1Callback);
        window.OnButton1Pressed("adir", "1234");
    }
    // std::cout << "--------------" << std::endl;
    // window.OnButton1Pressed("adir", "1234");

    // struct LoginResultEvent loginEvent(false, "EVENT_STRING_1"); 
    // display.OnLoginResult(loginEvent);





    return 0;
}

