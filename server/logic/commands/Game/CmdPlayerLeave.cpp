#include "CmdPlayerLeave.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include "Message.hpp"
#include "json.hpp"
#include "MatchManager.hpp"

using json = nlohmann::json;

namespace Monopoly::Game {
    void CmdPlayerLeave::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdPlayerLeave] Client " << msg.clientID << " is leaving the game." << std::endl;
        try {
            match->queuePlayerLeaver(msg.clientID);
            bool wasCurrentPlayer = (match->getCurrentPlayerID() == msg.clientID);

            // refreshMatchState(true) will process the leaver and potentially change the turn
            RefreshResult refresh = match->refreshMatchState(wasCurrentPlayer);
            std::vector<int> eliminated = refresh.newlyEliminated;
            MatchManager::getInstance()->removeClient(msg.clientID);
            match->setPlayerLeft(msg.clientID);
            std::vector<int> allPlayers = match->getActivePlayerIDs();

            for (IObserver* o : obs) {
                // Notify elimination
                if (!eliminated.empty()) {
                    json elimMsg = MessageBuilder::buildServerPush(Codes::EventType::PLAYER_ELIMINATED, {{"clientID", eliminated}});
                    o->update(elimMsg, allPlayers);
                }

                // If it was the current player, they effectively "ended their turn"
                if (wasCurrentPlayer) {
                    json endMsg = MessageBuilder::buildServerPush(Codes::EventType::END_TURN, {{"clientID", msg.clientID}});
                    o->update(endMsg, allPlayers);
                }

                if (refresh.turnChanged) {
                    match->nextTurn();
                    match->beginTurn();
                    json turnMsg = MessageBuilder::buildServerPush(Codes::EventType::TURN_CHANGED,
                        {
                            {"currentClientID", match->getCurrentPlayerID()},
                            {"nb_turn", match->getTurnNumber()}
                        }
                    );
                    o->update(turnMsg, allPlayers);
                }
            }

            // Check if game has ended or next turn needs to be started
            if (match->isFinished()) {
                json leaderboard = match->getLeaderboard();
                json endPayload = {
                    {"winnerID", leaderboard[0]["clientID"]},
                    {"classement", leaderboard}
                };
                json endMsg = MessageBuilder::buildServerPush(Codes::EventType::GAME_ENDED, endPayload);
                for (IObserver* o : obs) {
                    o->update(endMsg, allPlayers);
                }
            } else if (wasCurrentPlayer && !refresh.turnChanged) {
                // This case handles if for some reason the turn didn't change (e.g. game ended)
                match->setTurnPhase(GameState::TurnPhase::WAITING_NEXT_TURN_READY);
            }

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION PLAYER LEAVE: " << e.what() << std::endl;

            json errorResponse = MessageBuilder::buildError(
                msg.mainID,
                msg.subID,
                Codes::ErrorCode::CANNOT_BUY_HOUSE
            );

            std::vector<int> asker = {msg.clientID};
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }

    void CmdPlayerLeave::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdPlayerLeave cmd;
        cmd.execute(match, msg, obs);
    }
}