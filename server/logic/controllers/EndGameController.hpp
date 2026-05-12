#pragma once

#include "IController.hpp"
#include "Match.hpp"
#include "Message.hpp"
#include "IObserver.hpp"

using commandFunc = void(*)(Match*, const Message&, std::vector<IObserver*>);

class EndGameController : public IController {
private:
    std::vector<commandFunc> handlers;
    

public:
    EndGameController(std::vector<IObserver*> obs); 

    void handler(const Message& msg) override;
};
