#pragma once

#include "IController.hpp"

class GameController : public IController {
private:

public:
    void handler(Message msg);
};
