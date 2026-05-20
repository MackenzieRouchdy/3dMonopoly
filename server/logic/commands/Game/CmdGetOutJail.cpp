#include "CmdGetOutJail.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Game {
    void CmdGetOutJail::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdGetOutJail] Client " << msg.clientID << " is paying to get out of jail." << std::endl;
        try {
            match->removePlayerMoney(msg.clientID, 50);
            match->releasePlayerFromJail(msg.clientID);
            match->setTurnPhase(GameState::TurnPhase::BEFORE_ROLL);

            RefreshResult refresh = match->refreshMatchState();
            std::vector<int> eliminated = refresh.newlyEliminated;

            std::vector<int> allPlayers = match->getActivePlayerIDs();

            json responseServerPush = MessageBuilder::buildServerPush(Codes::EventType::GOT_OUT_OF_JAIL, {
                {"clientID", msg.clientID}
            });

            for (IObserver* o : obs) {
                o->update(responseServerPush, allPlayers);

                if (!eliminated.empty()) {
                    json elimMsg = MessageBuilder::buildServerPush(Codes::EventType::PLAYER_ELIMINATED, {{"clientID", eliminated}});
                    o->update(elimMsg, allPlayers);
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