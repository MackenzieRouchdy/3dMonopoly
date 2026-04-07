#pragma once

#include "IController.hpp"
#include "Match.hpp"
#include "Message.hpp"

using commandFunc = void (*)(Match*, const Message&, std::vector<IObserver*>);

class GameController : public IController {
private:
    std::vector<commandFunc> handlers;

public:
    GameController(IObserver& obs);

    void handler(const Message& msg) override;
};
