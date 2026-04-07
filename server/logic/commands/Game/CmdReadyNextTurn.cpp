#include "CmdReadyNextTurn.hpp"
#include "MatchManager.hpp"
#include "MessageBuilder.hpp"
#include "json.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {
    void CmdReadyNextTurn::execute(Match& match, Message& msg, std::vector<IObserver*> obs) {
        try {
            MatchManager* mm = MatchManager::getInstance();

            // Find the match using the matchID from the message
            int targetMatchID = msg.data.at("matchID");
            Match* targetMatch = mm->getMatchByID(targetMatchID);

            // Check if the match exists
            if (targetMatch == nullptr) {
                throw std::runtime_error("Match not found");
            }

            // Mark this player as ready for the next turn
            targetMatch->setPlayerReadyForNextTurn(msg.clientID);

            // Check if ALL players in the game are ready
            if (targetMatch->isEveryoneReadyForNextTurn()) {
                // If everyone is ready, we broadcast the new turn information
                
                // Build the TURN_CHANGED broadcast as defined in the protocol
                json payload = {
                    {"currentClientID", targetMatch->getCurrentPlayerID()} //
                };
                json responseServerPush = MessageBuilder::buildServerPush(TURN_CHANGED, payload);

                // Send
                std::vector<int> allPlayers = targetMatch->getAllClientID();
                for (IObserver* o : obs) {
                    o->update(responseServerPush, allPlayers);
                }
            }
            // If not everyone is ready, we do nothing and wait for other players' packets.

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
