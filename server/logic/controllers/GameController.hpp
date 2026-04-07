#pragma once

#include "IController.hpp"

typedef commandFunc (void(*)(Match*, const Message&, std::vector<IObserver*>))

class GameController : public IController {
private:
    std::vector<commandFunc> handlers;

public:
    GameController(IObserver& obs);

    void handler(const Message& msg) override;
};
