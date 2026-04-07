#include "CmdEndTurn.hpp"
#include "MatchManager.hpp"
#include "MessageBuilder.hpp"
#include "json.hpp"
#include "Code.hpp" // For event codes like END_TURN
#include <iostream>

namespace Monopoly::Game {
    void CmdEndTurn::execute(Match& match, Message& msg, std::vector<IObserver*> obs) {
        json responseServerPush;

        try {
            MatchManager* mm = MatchManager::getInstance();
            
            // Find the match the player is in
            Match* targetMatch = mm->getMatchByClientID(msg.clientID);

            // Validations (Security)
            if (targetMatch == nullptr) {
                throw std::runtime_error("NOT_IN_GAME");
            }

            // Test if it is really their turn
            if (targetMatch->getCurrentPlayerID() != msg.clientID) {
                throw std::runtime_error("NOT_YOUR_TURN");
            }

            // Optional but recommended: Check if the player has actually rolled the dice
            // You cannot end your turn if you haven't played!
            if (!targetMatch->hasRolledDice(msg.clientID)) {
                throw std::runtime_error("INVALID_ACTION"); //
            }

            // Update the server's internal state
            targetMatch->nextTurn();

            // Build the broadcast message
            json payload = {
                {"clientID", msg.clientID}
            };
            responseServerPush = MessageBuilder::buildServerPush(END_TURN, payload);

            // Get all players in the match & Broadcast to everyone in the match
            std::vector<int> allPlayers = targetMatch->getAllClientID();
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
