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
#include "IMatchState.hpp"

LobbyController::LobbyController(std::vector<IObserver*> obs) : IController(obs) {
    handlers.resize(10, nullptr);

    handlers[Codes::SubID::Lobby::CREATE_LOBBY] = &Monopoly::Lobby::CmdCreateLobby::run;
    handlers[Codes::SubID::Lobby::LEAVE_LOBBY] = &Monopoly::Lobby::CmdLeaveLobby::run;
    handlers[Codes::SubID::Lobby::JOIN_LOBBY] = &Monopoly::Lobby::CmdJoinLobby::run;
    handlers[Codes::SubID::Lobby::READY] = &Monopoly::Lobby::CmdReady::run;
    handlers[Codes::SubID::Lobby::START_GAME] = &Monopoly::Lobby::CmdStartGame::run;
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
        func(mm->getMatchByMatchID(msg.data["matchID"]), msg, obs);
    } else {
        Match* currentMatch = mm->getMatchByClientID(msg.clientID);
        returnExecute returnResult;
        returnResult = currentMatch->getState().canExecute(*currentMatch, msg.clientID, msg.mainID, msg.subID);

        if (currentMatch != nullptr && (returnResult.ok)) {
        func(currentMatch, msg, obs);
    } else {

        json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, returnResult.error);
        std::vector<int> asker = {msg.clientID};
        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }
    }
    }
}
