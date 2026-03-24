#pragma once

#include "IController.hpp"

class LobbyController : public IController {
public:
    LobbyController(IObserver& obs);

    void handler(const Message& msg) override;
};
