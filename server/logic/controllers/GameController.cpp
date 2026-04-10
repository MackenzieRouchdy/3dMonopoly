#include "GameController.hpp"
#include "MatchManager.hpp"
#include "CmdRollDice.hpp"
#include "CmdGetOutJail.hpp"
#include "CmdUseCard.hpp"
#include "CmdBuyProprety.hpp"
#include "CmdBuyHouse.hpp"
#include "CmdEndTurn.hpp"
#include "CmdReadyNextTurn.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>
#include <vector>

GameController::GameController(std::vector<IObserver*> obs) : IController(obs) {
    handlers.resize(10, nullptr);

    handlers[1] = &Monopoly::Game::CmdRollDice::run;
    handlers[2] = &Monopoly::Game::CmdGetOutJail::run;
    handlers[3] = &Monopoly::Game::CmdUseCard::run;
    handlers[4] = &Monopoly::Game::CmdBuyProprety::run;
    handlers[5] = &Monopoly::Game::CmdBuyHouse::run;
    handlers[6] = &Monopoly::Game::CmdEndTurn::run;
    handlers[7] = &Monopoly::Game::CmdReadyNextTurn::run;
}

void GameController::handler(const Message& msg) {
    if (msg.subID < 0 || msg.subID >= handlers.size()) {
        std::cerr << "GameyController: SubID hors limites (" << msg.subID << ")\n";
        return;
    }

    commandFunc func = handlers[msg.subID];

    MatchManager* mm = MatchManager::getInstance();
    Match* currentMatch = mm->getMatchByClientID(msg.clientID);

    if (currentMatch != nullptr) {
        Match& m = *currentMatch;
        func(m, msg, obs);
    } else {
        // Error
        json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, UNKNOWN_ERROR, "Action impossible : vous n'etes dans aucune partie active.");
        std::vector<int> asker = {msg.clientID};
        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }
    }
}
