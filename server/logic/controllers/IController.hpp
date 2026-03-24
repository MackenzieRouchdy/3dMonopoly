#pragma once

#include "IObserver.hpp"
#include "Message.hpp"

class IController {
protected:
    IObserver& obs;

public:
    IController(IObserver& observer) : obs(observer) {}
    virtual ~IController() = default;
    
    virtual void handler(const Message& msg) = 0;
};
