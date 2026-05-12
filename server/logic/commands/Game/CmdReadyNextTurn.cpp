#include "CmdReadyNextTurn.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {

    void CmdReadyNextTurn::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdReadyNextTurn] Client " << msg.clientID << " is ready for next turn." << std::endl;

        try {
            /*
                Un joueur qui n'est pas dans le match ne doit pas pouvoir
                participer au passage du tour.
            */
            if (!match->hasPlayer(msg.clientID)) {
                throw std::runtime_error("Player not in match");
            }

            /*
                Même si un joueur failli reste "actif" dans la session,
                il ne doit pas être nécessaire pour passer au prochain tour.
                Mais s'il envoie READY, ce n'est pas grave : on l'ignore
                dans le calcul allReady.
            */
            match->setPlayerReady(msg.clientID);

            /*
                getActivePlayerIDs() sert ici aux notifications.
                Dans notre conception, un joueur failli reste actif,
                donc cette liste doit exclure seulement les joueurs qui ont quitté.
            */
            std::vector<int> allPlayers = match->getActivePlayerIDs();

            json responseServerPush = MessageBuilder::buildServerPush(
                Codes::EventType::NEXT_TURN_READY,
                {
                    {"clientID", msg.clientID}
                }
            );

            for (IObserver* o : obs) {
                o->update(responseServerPush, allPlayers);
            }

            /*
                Pour passer au tour suivant, seuls les joueurs encore en jeu
                doivent être prêts :
                - pas bankrupt
                - pas leftGame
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

            match->nextTurn();
            match->setTurnPhase(GameState::TurnPhase::BEFORE_ROLL);

            RefreshResult refresh = match->refreshMatchState();
            std::vector<int> eliminated = refresh.newlyEliminated;

            allPlayers = match->getActivePlayerIDs();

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
