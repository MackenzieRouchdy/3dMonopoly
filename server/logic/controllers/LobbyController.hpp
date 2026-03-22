#pragma once

#include "IController.hpp"

class LobbyController : public IController {
private:

public:
    void handler(Message msg);
};
