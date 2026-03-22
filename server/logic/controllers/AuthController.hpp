#pragma once

#include "IController.hpp"

class AuthController : public IController {
private:
    void login(Message msg);
    void registerUser(Message msg);

public:
    void handler(Message msg);
};
