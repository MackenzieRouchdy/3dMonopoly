#include "LobbyController.hpp"
#include "MatchManager.hpp"
#include "MessageBuilder.hpp"
#include "CmdCreateLobby.hpp"
#include "CmdLeaveLobby.hpp"
#include "CmdJoinLobby.hpp"
#include "CmdStartGame.hpp"
#include "CmdReady.hpp"
#include "Code.hpp"
#include <iostream>

LobbyController::LobbyController(std::vector<IObserver*> obs) : IController(obs) {
    handlers.resize(10, nullptr);

    handlers[1] = &Monopoly::Lobby::CmdCreateLobby::run;
    handlers[2] = &Monopoly::Lobby::CmdLeaveLobby::run;
    handlers[3] = &Monopoly::Lobby::CmdJoinLobby::run;
    handlers[4] = &Monopoly::Lobby::CmdStartGame::run;
    handlers[5] = &Monopoly::Lobby::CmdReady::run;
}

void LobbyController::handler(const Message& msg) {
    if (msg.subID < 0 || msg.subID >= handlers.size()) {
        std::cerr << "LobbyController: SubID hors limites (" << msg.subID << ")\n";
        return;
    }

    commandFunc func = handlers[msg.subID];
    MatchManager* mm = MatchManager::getInstance();

    if (msg.subID == 1) {
        func(nullptr, msg, obs);
    } else if (msg.subID == 3) {
        if (mm->getMatchByMatchID(msg.data["matchID"]) == nullptr) {
            std::cout << "========================================AAAAAAAAAAAAAA" << std::endl;
        }

        func(mm->getMatchByMatchID(msg.data["matchID"]), msg, obs);
    } else {
        Match* currentMatch = mm->getMatchByClientID(msg.clientID);

        if (currentMatch != nullptr) {
            func(currentMatch, msg, obs);
        } else {
            // Error
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, UNKNOWN_ERROR, "Action impossible : vous n'etes dans aucune partie active.");
            std::vector<int> asker = {msg.clientID};
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }
}
