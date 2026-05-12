#include "CmdGetOutJail.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {

    void CmdGetOutJail::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdGetOutJail] Client "
                  << msg.clientID
                  << " is paying to get out of jail."
                  << std::endl;

        try {
            /*
                Le joueur paie 50 pour sortir de prison.
                Si ce paiement le met en faillite, IPlayer::removeMoney()
                doit le marquer bankrupt.
            */
            match->removePlayerMoney(msg.clientID, 50);

            RefreshResult refresh = match->refreshMatchState();
            std::vector<int> eliminated = refresh.newlyEliminated;

            /*
                Si le joueur est devenu failli après avoir payé,
                on ne le sort pas de prison et on ne lui redonne pas la main.
            */
            if (!match->getGameState().getPlayer(msg.clientID).isBankrupt()) {
                match->releasePlayerFromJail(msg.clientID);
                match->setTurnPhase(GameState::TurnPhase::BEFORE_ROLL);
            }

            std::vector<int> allPlayers = match->getActivePlayerIDs();

            /*
                Réponse directe au joueur qui paie pour sortir de prison.
                Les tests p2PayJail / p3PayJail attendent une réponse avec subID == 2.
            */
            json response = MessageBuilder::buildResponse(
                msg.mainID,
                msg.subID,
                {
                    {"clientID", msg.clientID},
                    {"inJail", match->isPlayerInJail(msg.clientID)},
                    {"money", match->getPlayerMoney(msg.clientID)}
                }
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(response, asker);
            }

            json responseServerPush = MessageBuilder::buildServerPush(
                Codes::EventType::GOT_OUT_OF_JAIL,
                {
                    {"clientID", msg.clientID},
                    {"inJail", match->isPlayerInJail(msg.clientID)},
                    {"money", match->getPlayerMoney(msg.clientID)}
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
            std::cout << "EXCEPTION GET OUT OF JAIL: " << e.what() << std::endl;

            json errorResponse = MessageBuilder::buildError(
                msg.mainID,
                msg.subID,
                Codes::ErrorCode::CANNOT_GET_OUT_JAIL
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }

    void CmdGetOutJail::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdGetOutJail cmd;
        cmd.execute(match, msg, obs);
    }

}
