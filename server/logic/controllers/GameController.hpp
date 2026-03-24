#pragma once

#include "IController.hpp"

class GameController : public IController {
public:
    GameController(IObserver& obs);

    void handler(const Message& msg) override;
};
