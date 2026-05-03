#pragma once

#include "IController.hpp"
#include "Message.hpp"
#include "IObserver.hpp"
#include "MatchManager.hpp"

class AuthController : public IController {
private:
    MatchManager& matchManager;
    void login(const Message& msg);
    void registerUser(const Message& msg);

public:
    AuthController(std::vector<IObserver*> obs, MatchManager& matchManager);
    
    void handler(const Message& msg) override;
};
