#include "CmdStartGame.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Lobby {
    void CmdStartGame::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        json responseServerPush;

        try {
            // Security: Check if the player has the right to start the game
            // Only the lobby owner can do this.
            if (match->getOwnerID() != msg.clientID) {
                throw std::runtime_error("NOT_LOBBY_OWNER");
            }

            // Check if there are enough players (e.g., minimum 2)
            if (match->getAllClientID().size() < 2) {
                throw std::runtime_error("NOT_ENOUGH_PLAYERS");
            }
            
            // Mark the current player as "Ready"
            match->setPlayerReady(msg.clientID);

            // Check if ALL players are ready
            if (match->areAllPlayersReady()) {
                // Start the game (update the state inside the Match object)
                match->start();

                // Build the broadcast message (Server Push)
                json payload = {
                    {"currentClientID", match->getCurrentPlayerID()}
                };

                // Get all players in the match
                responseServerPush = MessageBuilder::buildServerPush(Codes::SubID::EventType::TURN_CHANGED, payload);
                std::vector<int> allPlayers = match->getAllClientID();
                for (IObserver* o : obs) {
                    o->update(responseServerPush, allPlayers);
                }
            }

        } catch (const std::exception& e) {
            // If there is an error
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::IMPOSSIBLE_TO_LAUNCH);
            std::vector<int> asker = {msg.clientID};
            
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }
    
    void CmdStartGame::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdStartGame cmd;
        cmd.execute(match, msg, obs);
    }
}
