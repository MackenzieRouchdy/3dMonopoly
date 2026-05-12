#include "CmdUseCard.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {

    void CmdUseCard::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdUseCard] Client "
                  << msg.clientID
                  << " is using card ID: "
                  << msg.data.at("cardID")
                  << std::endl;

        try {
            int cardID = msg.data.at("cardID");

            if (match->isPlayerInJail(msg.clientID)) {
                match->setTurnPhase(GameState::TurnPhase::BEFORE_ROLL);
            }

            routeCardEffect(match, msg.clientID, cardID);

            RefreshResult refresh = match->refreshMatchState();
            std::vector<int> eliminated = refresh.newlyEliminated;

            std::vector<int> allPlayers = match->getActivePlayerIDs();

            /*
                Réponse directe au joueur qui utilise la carte.
                Les tests p3UseCard attendent une réponse avec subID == USE_CARD.
            */
            json response = MessageBuilder::buildResponse(
                msg.mainID,
                msg.subID,
                {
                    {"clientID", msg.clientID},
                    {"cardID", cardID},
                    {"newBalance", match->getPlayerMoney(msg.clientID)},
                    {"newPosition", match->getPlayerPosition(msg.clientID)},
                    {"inJail", match->isPlayerInJail(msg.clientID)}
                }
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(response, asker);
            }

            json responseServerPush = MessageBuilder::buildServerPush(
                Codes::EventType::USE_CARD,
                {
                    {"clientID", msg.clientID},
                    {"cardID", cardID},
                    {"newBalance", match->getPlayerMoney(msg.clientID)},
                    {"newPosition", match->getPlayerPosition(msg.clientID)},
                    {"inJail", match->isPlayerInJail(msg.clientID)}
                }
            );

            for (IObserver* o : obs) {
                o->update(responseServerPush, allPlayers);

                if (!eliminated.empty()) {
                    json elimMsg = MessageBuilder::buildServerPush(
                        Codes::EventType::PLAYER_ELIMINATED,
                        {
                            {"clientID", eliminated}
                        }
                    );

                    o->update(elimMsg, allPlayers);
                }

                if (refresh.turnChanged) {
                    json turnMsg = MessageBuilder::buildServerPush(
                        Codes::EventType::TURN_CHANGED,
                        {
                            {"currentClientID", match->getCurrentPlayerID()}
                        }
                    );

                    o->update(turnMsg, allPlayers);
                }
            }

            if (match->isFinished()) {
                json leaderboard = match->getLeaderboard();

                json endPayload = {
                    {"winnerID", leaderboard[0]["clientID"]},
                    {"classement", leaderboard}
                };

                json endMsg = MessageBuilder::buildServerPush(
                    Codes::EventType::GAME_ENDED,
                    endPayload
                );

                for (IObserver* o : obs) {
                    o->update(endMsg, allPlayers);
                }
            }

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION USE CARD: " << e.what() << std::endl;

            json errorResponse = MessageBuilder::buildError(
                msg.mainID,
                msg.subID,
                Codes::ErrorCode::CANNOT_USE_CARD
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }

    void CmdUseCard::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdUseCard cmd;
        cmd.execute(match, msg, obs);
    }

    void CmdUseCard::routeCardEffect(Match* match, int clientID, int cardID) {
        switch (cardID) {
            case 203:
            case 103:
                effectGetOutJailFree(match, clientID, cardID);
                break;

            default:
                throw std::runtime_error("UNKNOWN_OR_UNUSABLE_CARD_ID");
        }
    }

    void CmdUseCard::effectGetOutJailFree(Match* match, int clientID, int cardID) {
        match->releasePlayerFromJail(clientID);
        match->removePlayerCard(clientID, cardID);
    }

}
