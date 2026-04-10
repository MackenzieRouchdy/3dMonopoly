#include "CmdReady.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Lobby {
    void CmdReady::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        try {
            // Mark the current player as "Ready"
            match->setPlayerReady(msg.clientID);

            // Check if ALL players are ready
            if (match->areAllPlayersReady()) {
                
                // If everyone is ready, we start the first turn!
                json payload = {
                    {"currentClientID", match->getCurrentPlayerID()} //
                };

                // TURN_CHANGED should be defined in Code.hpp
                json responseServerPush = MessageBuilder::buildServerPush(TURN_CHANGED, payload);

                // Get all players in the match
                std::vector<int> allPlayers = match->getAllClientID();

                // Broadcast
                for (IObserver* o : obs) {
                    o->update(responseServerPush, allPlayers);
                }
            }

        } catch (const std::exception& e) {
            // If there is an error
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, UNKNOWN_ERROR, e.what());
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
