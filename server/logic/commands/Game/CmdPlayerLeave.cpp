#include "CmdPlayerLeave.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include "Message.hpp"
#include "json.hpp"

using json = nlohmann::json;

namespace Monopoly::Game {
    void CmdPlayerLeave::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdPlayerLeave] Client " << msg.clientID << " is leaving the game." << std::endl;
        try {
            if (match->getCurrentPlayerID() == msg.clientID) {
                match->setTurnPhase(GameState::TurnPhase::WAITING_NEXT_TURN_READY);

                std::vector<int> allPlayers = match->getAllClientID();
                json responseServerPush = MessageBuilder::buildServerPush(Codes::EventType::END_TURN, {{"clientID", msg.clientID}});

                RefreshResult refresh = match->refreshMatchState(true);
                std::vector<int> eliminated = refresh.newlyEliminated;

                for (IObserver* o : obs) {
                    o->update(responseServerPush, allPlayers);

                    if (!eliminated.empty()) {
                        json elimMsg = MessageBuilder::buildServerPush(Codes::EventType::PLAYER_ELIMINATED, {{"clientID", eliminated}});
                        o->update(elimMsg, allPlayers);
                    }
                }

            }

            match->queuePlayerLeaver(msg.clientID);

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