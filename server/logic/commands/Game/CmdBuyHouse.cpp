#include "CmdBuyHouse.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Game {
    void CmdBuyHouse::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        try {
            //Get the property ID the player wants to upgrade
            int propertyID = msg.data.at("propertyID");

            // Check if the player has enough money
            int housePrice = match->getHousePrice(propertyID);
            if (match->getPlayerMoney(msg.clientID) < housePrice) {
                throw std::runtime_error("INSUFFICIENT_FUNDS");
            }

            // Apply Consequences
            
            // Deduct the money from the player's balance
            match->removePlayerMoney(msg.clientID, housePrice);
            
            // Add a house to the specific property
            match->addHouseToProperty(propertyID);

            // Build the Broadcast message (Server Push)
            json payload = {
                {"clientID", msg.clientID},
                {"propertyID", propertyID},
                {"housesCount", match->getPropertyHouseCount(propertyID)},
                {"newBalance", match->getPlayerMoney(msg.clientID)}
            };
            json responseServerPush = MessageBuilder::buildServerPush(Codes::EventType::HOUSE_BUILT, payload);

            // Broadcast
            std::vector<int> allPlayers = match->getAllClientID();
            for (IObserver* o : obs) {
                o->update(responseServerPush, allPlayers);
            }

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION BUY HOUSE: " << e.what() << std::endl;

            // If there is an error
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::CANNOT_BUY_HOUSE);
            std::vector<int> asker = {msg.clientID};
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }
    
    void CmdBuyHouse::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdBuyHouse cmd;
        cmd.execute(match, msg, obs);
    }
}
