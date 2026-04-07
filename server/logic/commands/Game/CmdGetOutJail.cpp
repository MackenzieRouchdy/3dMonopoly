#include "CmdGetOutJail.hpp"
#include "MessageBuilder.hpp"
#include "json.hpp"
#include "Code.hpp" // Contains GOT_OUT_OF_JAIL and error codes
#include <iostream>

namespace Monopoly::Game {
    void CmdGetOutJail::execute(Match& match, Message& msg, std::vector<IObserver*> obs) {
        try {
            // Validations (Security & Monopoly Rules)

            // Check if the match exists
            if (match == nullptr) {
                throw std::runtime_error("Match not found");
            }
            
            // Check if it's the player's turn
            if (match.getCurrentPlayerID() != msg.clientID) {
                throw std::runtime_error("NOT_YOUR_TURN");
            }

            // Check if the player is actually in jail
            if (!match.isPlayerInJail(msg.clientID)) {
                throw std::runtime_error("NOT_IN_JAIL");
            }

            // Check if the player already rolled the dice
            if (match.hasRolledDice(msg.clientID)) {
                throw std::runtime_error("ALREADY_ROLLED_DICE");
            }
            
            // Check if they have enough money
            if (match.getPlayerMoney(msg.clientID) < 50) {
                throw std::runtime_error("INSUFFICIENT_FUNDS");
            }
            // Deduct $50
            match.removePlayerMoney(msg.clientID, 50);

            // Apply Consequences (Release the player)
            match.releasePlayerFromJail(msg.clientID);

            // Build the Broadcast message (Server Push)
            json payload = {
                {"clientID", msg.clientID},
            };
            json responseServerPush = MessageBuilder::buildServerPush(GOT_OUT_OF_JAIL, payload);

            // Broadcast to everyone
            std::vector<int> allPlayers = match.getAllClientID();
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
