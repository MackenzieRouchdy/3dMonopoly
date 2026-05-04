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
#include "Player.hpp"
#include <iostream>
#include <vector>
#include <algorithm>
#include "IMatchState.hpp"

GameController::GameController(std::vector<IObserver*> obs) : IController(obs) {
    handlers.resize(10, nullptr);

    handlers[Codes::SubID::Game::DICE_ROLLED] = &Monopoly::Game::CmdRollDice::run;
    handlers[Codes::SubID::Game::GOT_OUT_OF_JAIL] = &Monopoly::Game::CmdGetOutJail::run;
    handlers[Codes::SubID::Game::USE_CARD] = &Monopoly::Game::CmdUseCard::run;
    handlers[Codes::SubID::Game::PROPERTY_BOUGHT] = &Monopoly::Game::CmdBuyProprety::run;
    handlers[Codes::SubID::Game::HOUSE_BUILT] = &Monopoly::Game::CmdBuyHouse::run;
    handlers[Codes::SubID::Game::END_TURN] = &Monopoly::Game::CmdEndTurn::run;
    handlers[Codes::SubID::Game::READY_NEXT_TURN] = &Monopoly::Game::CmdReadyNextTurn::run;
}

void GameController::handler(const Message& msg) {
    if (msg.subID < 0 || msg.subID >= handlers.size()) {
        std::cerr << "GameyController: SubID hors limites (" << msg.subID << ")\n";
        return;
    }

    commandFunc func = handlers[msg.subID];
    if (func == nullptr) {
    std::cerr << "GameController: no handler for subID " << msg.subID << "\n";
    return;
    }

    MatchManager* mm = MatchManager::getInstance();
    Match* currentMatch = mm->getMatchByClientID(msg.clientID);

    if (currentMatch == nullptr) {
        json errorResponse = MessageBuilder::buildError(
            msg.mainID, msg.subID, Codes::ErrorCode::UNKNOWN_ERROR
        );
        std::vector<int> asker = {msg.clientID};
        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }
        return;
    }

    if (currentMatch->hasPlayer(msg.clientID) && !currentMatch->isPlayerConnected(msg.clientID)) {
        std::cout << "[AUTO] Rejected stale command from disconnected clientID "
                  << msg.clientID << "\n";
        return;
    }

    returnExecute returnResult = currentMatch->getState().canExecute(*currentMatch, msg);

    if (returnResult.ok) {
        func(currentMatch, msg, obs);
    } else {
        json errorResponse = MessageBuilder::buildError(
            msg.mainID, msg.subID, returnResult.error
        );
        std::vector<int> asker = {msg.clientID};
        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }
    }

}

bool GameController::autoCommand(Match* match, int playerID, int subID, const json& data) {
    if (subID < 0 || subID >= (int)handlers.size() || handlers[subID] == nullptr) {
        return false;
    }

    Message msg(Codes::MainID::GAME, subID, playerID, data);
    returnExecute result = match->getState().canExecute(*match, msg);
    if (!result.ok) {
        return false;
    }

    handlers[subID](match, msg, obs);
    return true;
}

bool GameController::tryAutoEndTurn(Match* match, int playerID) {
    std::cout << "[AUTO] Ending turn for disconnected clientID=" << playerID << "\n";
    return autoCommand(match, playerID, Codes::SubID::Game::END_TURN, json::object());
}

void GameController::autoPlayDisconnected(Match* match) {
    if (match == nullptr || !match->isPlaying()) {
        return;
    }

    if (!match->beginAutoPlay()) {
        std::cout << "[AUTO] Ignored duplicate auto-play wakeup; auto-play already running\n";
        return;
    }

    for (int guard = 0; guard < 32 && match->isPlaying(); ++guard) {
        bool acted = false;

        if (match->getTurnPhase() == GameState::TurnPhase::WAITING_NEXT_TURN_READY) {
            for (const Player& player : match->getPlayers()) {
                if (!player.isConnected() && !player.checkIsReady()) {
                    Message ready(Codes::MainID::GAME, Codes::SubID::Game::READY_NEXT_TURN, player.getId(), json::object());
                    if (match->getState().canExecute(*match, ready).ok) {
                        std::cout << "[AUTO] Readying disconnected clientID "
                                  << player.getId() << "\n";
                        handlers[Codes::SubID::Game::READY_NEXT_TURN](match, ready, obs);
                        acted = true;
                        break;
                    }
                }
            }

            if (acted) {
                continue;
            }
        }

        int current = match->getCurrentPlayerID();
        bool connected = match->hasPlayer(current) && match->isPlayerConnected(current);

        std::cout << "[AUTO] Considering auto-play: currentClientID=" << current
                  << " connected=" << (connected ? "true" : "false")
                  << " phase=" << match->getTurnPhaseName()
                  << " turnId=" << match->getTurnID() << "\n";

        if (!match->hasPlayer(current) || connected) {
            break;
        }

        if (!match->shouldAutoPlayCurrentPhase(current)) {
            std::cout << "[AUTO] Ignored duplicate auto-play for clientID="
                      << current << " turnId=" << match->getTurnID()
                      << " phase=" << match->getTurnPhaseName() << "\n";
            break;
        }

        match->markAutoPlayedCurrentPhase(current);

        switch (match->getTurnPhase()) {
            case GameState::TurnPhase::JAIL_CHOICE:
            case GameState::TurnPhase::BEFORE_ROLL:
                if (match->hasRolledDice(current)) {
                    std::cout << "[AUTO] Ignored duplicate auto-play attempt for clientID "
                              << current << "\n";
                    acted = tryAutoEndTurn(match, current);
                    break;
                }

                std::cout << "[AUTO] Rolling dice for disconnected clientID=" << current << "\n";
                acted = autoCommand(match, current, Codes::SubID::Game::DICE_ROLLED, json::object());
                if (acted) {
                    match->markAutoRollCurrentTurn(current);
                }
                break;

            case GameState::TurnPhase::PROPERTY_CHOICE:
                std::cout << "[AUTO] Landed on tile/property "
                          << match->getPlayerPosition(current) << "\n";
                std::cout << "[AUTO] Declining optional purchase for clientID="
                          << current << " propertyID="
                          << match->getPlayerPosition(current) << "\n";
                acted = tryAutoEndTurn(match, current);
                break;

            case GameState::TurnPhase::BUILD_CHOICE:
                std::cout << "[AUTO] Declined optional build for clientID "
                          << current << "\n";
                acted = tryAutoEndTurn(match, current);
                break;

            case GameState::TurnPhase::WAITING_NEXT_TURN:
                acted = tryAutoEndTurn(match, current);
                break;

            case GameState::TurnPhase::WAITING_NEXT_TURN_READY:
                acted = autoCommand(match, current, Codes::SubID::Game::READY_NEXT_TURN, json::object());
                break;

            case GameState::TurnPhase::TURN_START:
                acted = false;
                break;
        }

        if (!acted) {
            break;
        }
    }

    match->endAutoPlay();
}
