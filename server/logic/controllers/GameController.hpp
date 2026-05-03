#pragma once

#include "IController.hpp"
#include "IMatchState.hpp"
#include "Match.hpp"
#include "Message.hpp"
#include "IObserver.hpp"

using commandFunc = void(*)(Match*, const Message&, std::vector<IObserver*>);

class GameController : public IController {
private:
    std::vector<commandFunc> handlers;
    bool autoCommand(Match* match, int playerID, int subID, const json& data);
    bool tryAutoEndTurn(Match* match, int playerID);
    

public:
    GameController(std::vector<IObserver*> obs); 

    void handler(const Message& msg) override;
    void autoPlayDisconnected(Match* match);
};
