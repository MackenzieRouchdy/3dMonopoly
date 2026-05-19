#pragma once

#include "IController.hpp"
#include "Match.hpp"
#include "Message.hpp"
#include "IObserver.hpp"


class EndGameController : public IController {
public:
    using commandFunc = void(*)(Match*, const Message&, std::vector<IObserver*>);

private:
    std::vector<commandFunc> handlers;

public:
    EndGameController(std::vector<IObserver*> obs); 

    void handler(const Message& msg) override;
};
