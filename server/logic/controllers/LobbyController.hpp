#pragma once

#include "IController.hpp"

typedef commandFunc (void(*)(Match*, const Message&, std::vector<IObserver*>))

class LobbyController : public IController {
public:
    std::vector<commandFunc> handlers;

    LobbyController(IObserver& obs);

    void handler(const Message& msg) override;
};
