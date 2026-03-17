#pragma once
#include "IObserver.hpp"
#include "Message.hpp"

class IController {
private:
    IObserver obs;

public:
    void handler(Message msg) = 0;
};
