#include "CmdLeaveLobby.hpp"
#include "MatchManager.hpp"
#include "MessageBuilder.hpp"
#include "json.hpp"
#include "Code.hpp"
#include <iostream>
#include <algorithm>

namespace Monopoly::Lobby {
    void CmdLeaveLobby::execute(Match& match, Message& msg, std::vector<IObserver*> obs) {
        json responseServerPush;
        std::vector<int> otherPlayers;

        try {
            MatchManager* mm = MatchManager::getInstance();

            // Remove the player from the match
            match->removePlayer(msg.clientID);
            MatchManager* mm = MatchManager::getInstance();
            mm->removeClient(msg.clientID);

            // Get all players BEFORE the client leaves (to know who to notify)
            otherPlayers = targetMatch->getAllClientID();

            // Optional: If the match is empty, we can delete it
            if (otherPlayers.empty()) {
                mm->deleteMatch(msg.data.at("matchID"));
            } else {
                // Build the message for the other players (Server Push)
                json payload = {
                    {"clientID", msg.clientID}
                };

                responseServerPush = MessageBuilder::buildServerPush(LOBBY_PLAYER_LEFT, payload);
                
                // Send the notification to the other players
                for (IObserver* o : obs) {
                    o->update(responseServerPush, otherPlayers);
                }
            }

        } catch (const std::exception& e) {
            // If there is an error
            std::vector<int> asker = {msg.clientID};
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, UNKNOWN_ERROR, e.what());
            
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }
}
