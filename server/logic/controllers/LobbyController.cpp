#include "LobbyController.hpp"
#include "MessageBuilder.hpp"
#include <vector>
#include "MatchManager.hpp"
#include <iostream>
// #include "CmdCreateLobby.hpp"
// #include "CmdJoinLobby.hpp"
// #include "CmdLeaveLobby.hpp"
// #include "CmdReady.hpp"
// #include "CmdStartGame.hpp"

LobbyController::LobbyController(IObserver& obs) : IController(obs) {
    handlers.resize(10, nullptr);

    // handlers[1] = &Monopoly::Lobby::CmdCreateLobby::execute;
    // handlers[2] = &Monopoly::Lobby::CmdLeaveLobby::execute;
    // handlers[3] = &Monopoly::Lobby::CmdJoinLobby::execute;
    // handlers[4] = &Monopoly::Lobby::CmdStartGame::execute;
    // handlers[5] = &Monopoly::Lobby::CmdReady::execute;
}

void LobbyController::handler(const Message& msg) {
    if (msg.subID < 0 || msg.subID >= handlers.size()) {
        std::cerr << "LobbyController: SubID hors limites (" << msg.subID << ")\n";
        return;
    }

    commandFunc func = handlers[msg.subID];

    std::vector<IObserver*> obsList = {&obs};

    MatchManager* mm = MatchManager::getInstance();
    Match* currentMatch = mm->getMatchByClientID(msg.clientID);

    func(currentMatch, msg, obsList);
}
