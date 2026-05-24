#include "CmdReadyNextTurn.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Game {
    void CmdReadyNextTurn::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdReadyNextTurn] Client " << msg.clientID << " is ready for the next turn." << std::endl;
        try {
            match->setPlayerReady(msg.clientID);

            if (match->areAllPlayersReady()) {
                match->resetAllPlayersReady();
                match->nextTurn();
                match->beginTurn();

                RefreshResult refresh = match->refreshMatchState();
                std::vector<int> eliminated = refresh.newlyEliminated;

                std::vector<int> allPlayers = match->getActivePlayerIDs();

                json responseServerPush = MessageBuilder::buildServerPush(Codes::EventType::TURN_CHANGED, {
                    {"currentClientID", match->getCurrentPlayerID()},
                    {"nb_turn", match->getTurnNumber()}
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