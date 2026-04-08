#include "GameController.hpp"
#include "MessageBuilder.hpp"
#include "MatchManager.hpp"
#include <vector>
#include <iostream>

GameController::GameController(IObserver& obs) : IController(obs) {
    handlers.resize(10, nullptr);

    // handlers[1] = &Monopoly::Game::CmdRollDice::execute;
    // handlers[2] = &Monopoly::Game::CmdGetOutJail::execute;
    // handlers[3] = &Monopoly::Game::CmdUseCard::execute;
    // handlers[4] = &Monopoly::Game::CmdBuyProprety::execute;
    // handlers[5] = &Monopoly::Game::CmdBuyHouse::execute;
    // handlers[6] = &Monopoly::Game::CmdEndTurn::execute;
    // handlers[7] = &Monopoly::Game::CmdReadyNextTurn::execute;
}

void GameController::handler(const Message& msg) {
    if (msg.subID < 0 || msg.subID >= handlers.size()) {
        std::cerr << "GameyController: SubID hors limites (" << msg.subID << ")\n";
        return;
    }

    commandFunc func = handlers[msg.subID];

    std::vector<IObserver*> obsList = {&obs};

    MatchManager* mm = MatchManager::getInstance();
    Match* currentMatch = mm->getMatchByClientID(msg.clientID);

    func(currentMatch, msg, obsList);
}
