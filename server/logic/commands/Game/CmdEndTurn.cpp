#include "CmdEndTurn.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {

    void CmdEndTurn::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdEndTurn] Client " << msg.clientID << " ended their turn." << std::endl;

        try {
            match->setTurnPhase(GameState::TurnPhase::WAITING_NEXT_TURN_READY);

            match->incrementPlayerTurn(msg.clientID);

            RefreshResult refresh = match->refreshMatchState(true);
            std::vector<int> eliminated = refresh.newlyEliminated;

            std::vector<int> allPlayers = match->getActivePlayerIDs();

            /*
                Réponse directe au joueur qui termine son tour.
                Les tests p1EndTurn / p2EndTurn / p3EndTurn attendent une réponse
                avec subID == END_TURN.
            */
            json response = MessageBuilder::buildResponse(
                msg.mainID,
                msg.subID,
                {
                    {"clientID", msg.clientID}
                }
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(response, asker);
            }

            json responseServerPush = MessageBuilder::buildServerPush(
                Codes::EventType::END_TURN,
                {
                    {"clientID", msg.clientID}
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
            std::cout << "EXCEPTION END TURN: " << e.what() << std::endl;

            json errorResponse = MessageBuilder::buildError(
                msg.mainID,
                msg.subID,
                Codes::ErrorCode::CANNOT_END_TURN
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }

    void CmdEndTurn::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdEndTurn cmd;
        cmd.execute(match, msg, obs);
    }

}
