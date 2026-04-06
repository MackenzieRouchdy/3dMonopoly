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
            MatchManager* mm = MatchManager::getInstance();

            // Get the match ID from the client's request
            int targetMatchID = msg.data.at("matchID");
            Match* targetMatch = mm->getMatchByID(targetMatchID);

            // Check if the match exists
            if (targetMatch == nullptr) {
                throw std::runtime_error("Match not found");
            }

            // Security: Check if the player has the right to start the game
            // Only the lobby owner can do this.
            if (targetMatch->getOwnerID() != msg.clientID) {
                throw std::runtime_error("NOT_LOBBY_OWNER");
            }

            // Check if there are enough players (e.g., minimum 2)
            if (targetMatch->getAllClientID().size() < 2) {
                throw std::runtime_error("NOT_ENOUGH_PLAYERS");
            }

            // Start the game (update the state inside the Match object)
            targetMatch->start();

            // Build the broadcast message (Server Push)
            json payload = {};

            // GAME_STARTED should be defined in Code.hpp
            responseServerPush = MessageBuilder::buildServerPush(GAME_STARTED, payload);

            // Get all players in the match
            std::vector<int> allPlayers = targetMatch->getAllClientID();

            // Send the "Game Started" notification to EVERYONE in the lobby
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
