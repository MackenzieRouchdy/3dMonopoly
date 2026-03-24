#pragma once

#include "IController.hpp"

class AuthController : public IController {
private:
    void login(const Message& msg);
    void registerUser(const Message& msg);

public:
    AuthController(IObserver& obs);

    void handler(const Message& msg) override;
};
