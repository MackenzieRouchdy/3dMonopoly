#pragma once

#include "IController.hpp"
#include "Message.hpp"
#include "IObserver.hpp"
#include "Match.hpp"

class AuthController : public IController {
public:
    using commandFunc = void(*)(Match*, const Message&, std::vector<IObserver*>);

private:
    std::vector<commandFunc> handlers;

public:
    AuthController(std::vector<IObserver*>);

    void handler(const Message& msg) override;
};
