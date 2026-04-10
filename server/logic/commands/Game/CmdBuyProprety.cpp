#include "CmdBuyProprety.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Game {
    void CmdBuyProprety::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        try {
            //Get the property ID the player wants to upgrade
            int propertyID = msg.data.at("propertyID");

            // Validations (Security & Monopoly Rules)
            
            // Check if it's the player's turn 
            if (match->getCurrentPlayerID() != msg.clientID) {
                throw std::runtime_error("NOT_YOUR_TURN");
            }

            // Is the property already owned?
            if (match->getPropertyOwner(propertyID) != -1) {
                throw std::runtime_error("PROPERTY_ALREADY_OWNED");
            }

            // Does the player have enough money?
            int propertyPrice = match->getPropertyPrice(propertyID);
            if (match->getPlayerMoney(msg.clientID) < propertyPrice) {
                throw std::runtime_error("INSUFFICIENT_FUNDS");
            }

            // Apply Consequences
            
            // Deduct the money from the player's balance
            match->removePlayerMoney(msg.clientID, propertyPrice);
            
            // Set the player as the new owner of the property
            match->setPropertyOwner(propertyID, msg.clientID);

            // Build the Broadcast message (Server Push)
            json payload = {
                {"clientID", msg.clientID},
                {"propertyID", propertyID},
                {"newBalance", match->getPlayerMoney(msg.clientID)}
            };
            json responseServerPush = MessageBuilder::buildServerPush(Codes::SubID::EventType::PROPERTY_BOUGHT, payload);

            // Broadcast the visual update to everyone in the game
            std::vector<int> allPlayers = match->getAllClientID();
            for (IObserver* o : obs) {
                o->update(responseServerPush, allPlayers);
            }

        } catch (const std::exception& e) {
            // If there is an error
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::CANNOT_BUY_PROPERTY);
            std::vector<int> asker = {msg.clientID};
            
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }
    
    void CmdBuyProprety::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdBuyProprety cmd;
        cmd.execute(match, msg, obs);
    }
}
