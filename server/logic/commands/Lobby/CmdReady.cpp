#include "CmdReady.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Lobby {
    void CmdReady::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        try {
            // Mark the current player as "Ready"
            match->setPlayerReady(msg.clientID);

            // The current player is ready
            json payload = {
                {"clientID", msg.clientID}
            };
            json responseServerPush = MessageBuilder::buildServerPush(Codes::SubID::Lobby::READY, payload);

            // Broadcast
            std::vector<int> allPlayers = match->getAllClientID();
            for (IObserver* o : obs) {
                o->update(responseServerPush, allPlayers);
            }

            // Check if ALL players are ready
            if (match->areAllPlayersReady()) {
                // If everyone is ready, we start the first turn!
                json payload = {
                    {"clientID", msg.clientID}
                };
                json responseServerPush = MessageBuilder::buildServerPush(Codes::SubID::EventType::GAME_STARTED, payload);

                // Get all players in the match
                std::vector<int> allPlayers = match->getAllClientID();

                // Broadcast
                for (IObserver* o : obs) {
                    o->update(responseServerPush, allPlayers);
                }
            }

        } catch (const std::exception& e) {
            // If there is an error
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::IMPOSSIBLE_TO_BE_READY);
            std::vector<int> asker = {msg.clientID};
            
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }
    
    void CmdReady::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdReady cmd;
        cmd.execute(match, msg, obs);
    }
}
