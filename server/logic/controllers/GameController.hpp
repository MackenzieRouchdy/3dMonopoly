#pragma once

#include "IController.hpp"
#include "IMatchState.hpp"
class Match;
struct Message;
class IObserver;

using commandFunc = void(*)(Match*, const Message&, std::vector<IObserver*>);

class GameController : public IController {
private:
    std::vector<commandFunc> handlers;
    returnExecute returnResult;

public:
    GameController(std::vector<IObserver*> obs); 

    void handler(const Message& msg) override;
};
