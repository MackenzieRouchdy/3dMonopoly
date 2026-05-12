#include "CmdReadyNextTurn.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {

    void CmdReadyNextTurn::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdReadyNextTurn] Client " << msg.clientID << " is ready for next turn." << std::endl;

        try {
            if (!match->hasPlayer(msg.clientID)) {
                throw std::runtime_error("Player not in match");
            }

            match->setPlayerReady(msg.clientID);

            /*
                On répond seulement au joueur qui a envoyé READY.
                On n'utilise pas NEXT_TURN_READY car cet EventType n'existe pas
                dans votre Code.hpp.
            */
            json response = MessageBuilder::buildResponse(
                msg.mainID,
                msg.subID,
                json::object()
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(response, asker);
            }

            /*
                Pour passer au tour suivant, seuls les joueurs encore en jeu
                doivent être prêts :
                - pas bankrupt
                - pas leftGame

                Les joueurs faillis peuvent rester actifs dans la session,
                mais ils ne doivent pas bloquer le passage au tour suivant.
            */
            bool allReady = true;

            for (const auto& player : match->getPlayers()) {
                if (player->isBankrupt() || player->getHasLeftGame()) {
                    continue;
                }

                if (!match->isPlayerReady(player->getId())) {
                    allReady = false;
                    break;
                }
            }

            if (!allReady) {
                return;
            }

            match->resetAllPlayersReady();
            match->nextTurn();
            match->beginTurn();

            RefreshResult refresh = match->refreshMatchState();
            std::vector<int> eliminated = refresh.newlyEliminated;

            std::vector<int> allPlayers = match->getActivePlayerIDs();

            for (IObserver* o : obs) {
                if (!eliminated.empty()) {
                    json elimMsg = MessageBuilder::buildServerPush(
                        Codes::EventType::PLAYER_ELIMINATED,
                        {
                            {"clientID", eliminated}
                        }
                    );

                    o->update(elimMsg, allPlayers);
                }

                json turnMsg = MessageBuilder::buildServerPush(
                    Codes::EventType::TURN_CHANGED,
                    {
                        {"currentClientID", match->getCurrentPlayerID()}
                    }
                );

                o->update(turnMsg, allPlayers);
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
            std::cout << "EXCEPTION READY NEXT TURN: " << e.what() << std::endl;

            json errorResponse = MessageBuilder::buildError(
                msg.mainID,
                msg.subID,
                Codes::ErrorCode::CANNOT_READY_NEXT_TURN
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }

    void CmdReadyNextTurn::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdReadyNextTurn cmd;
        cmd.execute(match, msg, obs);
    }

}
