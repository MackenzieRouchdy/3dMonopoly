#pragma once

#include "IController.hpp"

class Match;
struct Message;
class IObserver;

using commandFunc = void (*)(Match*, const Message&, std::vector<IObserver*>);

class LobbyController : public IController {
private:
    std::vector<commandFunc> handlers;
    

public:
    LobbyController(std::vector<IObserver*> obs);

    void handler(const Message& msg) override;
};
