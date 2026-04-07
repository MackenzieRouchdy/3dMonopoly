#include "CmdStartGame.hpp"
#include "MatchManager.hpp"
#include "MessageBuilder.hpp"
#include "json.hpp"
#include "Code.hpp" // Contains GAME_STARTED and error codes
#include <iostream>

namespace Monopoly::Lobby {
    void CmdStartGame::execute(Match& match, Message& msg, std::vector<IObserver*> obs) {
        json responseServerPush;

        try {
            // Check if the match exists
            if (match == nullptr) {
                throw std::runtime_error("Match not found");
            }

            // Security: Check if the player has the right to start the game
            // Only the lobby owner can do this.
            if (match->getOwnerID() != msg.clientID) {
                throw std::runtime_error("NOT_LOBBY_OWNER");
            }

            // Check if there are enough players (e.g., minimum 2)
            if (match->getAllClientID().size() < 2) {
                throw std::runtime_error("NOT_ENOUGH_PLAYERS");
            }

            // Start the game (update the state inside the Match object)
            match->start();

            // Build the broadcast message (Server Push)
            json payload = {};

            // Get all players in the match
            responseServerPush = MessageBuilder::buildServerPush(GAME_STARTED, payload);
            std::vector<int> allPlayers = match->getAllClientID();
            for (IObserver* o : obs) {
                o->update(responseServerPush, allPlayers);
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
