#include "CmdReady.hpp"
#include "MatchManager.hpp"
#include "MessageBuilder.hpp"
#include "json.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Lobby {
    void CmdReady::execute(Match& match, Message& msg, std::vector<IObserver*> obs) {
        try {
            // Check if the match exists
            if (match == nullptr) {
                throw std::runtime_error("Match not found");
            }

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
}
