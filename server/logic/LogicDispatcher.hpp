#pragma once

#include "ThreadSafeQueue.hpp"
#include "IObserver.hpp"
#include "Message.hpp"
#include "GameController.hpp"
#include "LobbyController.hpp"
#include "AuthController.hpp"

class LogicDispatcher {
private:
    ThreadSafeQueue& queue;
    IObserver& networkObserver;

    GameController game;
    LobbyController lobby;
    AuthController auth;
    
    void dispatch(Message msg);

public:
    LogicDispatcher(ThreadSafeQueue& queue, IObserver& networkObserver);
    ~LogicDispatcher() = default;

    void run ();
};
