#include "GameController.hpp"
#include "MatchManager.hpp"
#include "CmdRollDice.hpp"
#include "CmdGetOutJail.hpp"
#include "CmdUseCard.hpp"
#include "CmdBuyProprety.hpp"
#include "CmdBuyHouse.hpp"
#include "CmdEndTurn.hpp"
#include "CmdReadyNextTurn.hpp"
#include "CmdPlayerLeave.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>
#include <vector>
#include "IMatchState.hpp"

GameController::GameController(std::vector<IObserver*> obs) : IController(obs) {
    /*
        PLAYER_LEAVE est le plus grand subID utilisé ici.
        Il faut donc une taille de PLAYER_LEAVE + 1 pour pouvoir accéder
        à handlers[PLAYER_LEAVE] sans débordement.
    */
    handlers.resize(Codes::SubID::Game::PLAYER_LEAVE + 1, nullptr);

    handlers[Codes::SubID::Game::DICE_ROLLED] = &Monopoly::Game::CmdRollDice::run;
    handlers[Codes::SubID::Game::GOT_OUT_OF_JAIL] = &Monopoly::Game::CmdGetOutJail::run;
    handlers[Codes::SubID::Game::USE_CARD] = &Monopoly::Game::CmdUseCard::run;
    handlers[Codes::SubID::Game::PROPERTY_BOUGHT] = &Monopoly::Game::CmdBuyProprety::run;
    handlers[Codes::SubID::Game::HOUSE_BUILT] = &Monopoly::Game::CmdBuyHouse::run;
    handlers[Codes::SubID::Game::END_TURN] = &Monopoly::Game::CmdEndTurn::run;
    handlers[Codes::SubID::Game::READY_NEXT_TURN] = &Monopoly::Game::CmdReadyNextTurn::run;
    handlers[Codes::SubID::Game::PLAYER_LEAVE] = &Monopoly::Game::CmdPlayerLeave::run;
}

void GameController::handler(const Message& msg) {
    std::cout << "[GameController] Handling message SubID: "
              << msg.subID
              << " from Client: "
              << msg.clientID
              << std::endl;

    if (msg.subID < 0 || msg.subID >= static_cast<int>(handlers.size())) {
        std::cerr << "[GameController] Error: SubID hors limites ("
                  << msg.subID
                  << ")\n";

        json errorResponse = MessageBuilder::buildError(
            msg.mainID,
            msg.subID,
            Codes::ErrorCode::UNKNOWN_ERROR
        );

        std::vector<int> asker = {msg.clientID};

        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }

        return;
    }

    commandFunc func = handlers[msg.subID];

    if (func == nullptr) {
        std::cerr << "[GameController] Error: no handler for subID "
                  << msg.subID
                  << "\n";

        json errorResponse = MessageBuilder::buildError(
            msg.mainID,
            msg.subID,
            Codes::ErrorCode::UNKNOWN_ERROR
        );

        std::vector<int> asker = {msg.clientID};

        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }

        return;
    }

    MatchManager* mm = MatchManager::getInstance();
    Match* currentMatch = mm->getMatchByClientID(msg.clientID);

    if (currentMatch == nullptr) {
        std::cerr << "[GameController] Match not found for client "
                  << msg.clientID
                  << std::endl;

        json errorResponse = MessageBuilder::buildError(
            msg.mainID,
            msg.subID,
            Codes::ErrorCode::UNKNOWN_ERROR
        );

        std::vector<int> asker = {msg.clientID};

        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }

        return;
    }

    returnExecute returnResult = currentMatch->getState().canExecute(*currentMatch, msg);

    if (returnResult.ok) {
        std::cout << "[GameController] Command execution OK for SubID: "
                  << msg.subID
                  << std::endl;

        func(currentMatch, msg, obs);
    } else {
        std::cerr << "[GameController] Command execution FAILED for SubID: "
                  << msg.subID
                  << " - Error: "
                  << returnResult.error
                  << std::endl;

        json errorResponse = MessageBuilder::buildError(
            msg.mainID,
            msg.subID,
            returnResult.error
        );

        std::vector<int> asker = {msg.clientID};

        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }
    }
}
