#include "CmdLeaveLobby.hpp"
#include "MatchManager.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Lobby {
    void CmdLeaveLobby::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        json responseServerPush;
        std::vector<int> otherPlayers;

        try {
            // Remove the player from the match
            match->removePlayer(msg.clientID);
            MatchManager* mm = MatchManager::getInstance();
            mm->removeClient(msg.clientID);

            // Get all players BEFORE the client leaves (to know who to notify)
            otherPlayers = match->getAllClientID();

            // If the match is empty, we can delete it
            if (otherPlayers.empty()) {
                mm->deleteMatch(msg.data.at("matchID"));
            } else {
                // Build the message for the other players (Server Push)
                json payload = {
                    {"clientID", msg.clientID}
                };

                responseServerPush = MessageBuilder::buildServerPush(Codes::EventType::LOBBY_PLAYER_LEFT, payload);
                
                // Send the notification to the other players
                for (IObserver* o : obs) {
                    o->update(responseServerPush, otherPlayers);
                }
            }

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION LEAVE LOBBY: " << e.what() << std::endl;

            // If there is an error
            std::vector<int> asker = {msg.clientID};
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::IMPOSSIBLE_TO_LEAVE);
            
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }
    
    void CmdLeaveLobby::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdLeaveLobby cmd;
        cmd.execute(match, msg, obs);
    }
}
