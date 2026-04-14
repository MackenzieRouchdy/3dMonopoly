#include "CmdRollDice.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {

    void CmdRollDice::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        // 0. Initialize Random Number Generator
        std::srand(std::time(nullptr));

        json responseServerPush;
        int d1 = 0, d2 = 0, cardID = -1;

        try {
            // Run the test
            runTests(match, msg);

            // Generate random dice values
            d1 = (std::rand() % 6) + 1;
            d2 = (std::rand() % 6) + 1;

            // Apply silent consequences to the server's internal state
            applyConsequences(match, msg.clientID, d1, d2, &cardID);

            // Build the broadcast message (Server Push)
            json payload = {
                {"clientID", msg.clientID},
                {"dice1", d1},
                {"dice2", d2},
                {"card", cardID}
            };

            responseServerPush = MessageBuilder::buildServerPush(Codes::SubID::EventType::DICE_ROLLED, payload);

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION ROLL: " << e.what() << std::endl;
            // Send error ONLY to the player who asked
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::CANNOT_ROLL_DICE);
            std::vector<int> asker = {msg.clientID};
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
            return;
        }

        // Send the broadcast to all players in the match
        std::vector<int> allPlayers = match->getAllClientID();
        for (IObserver* o : obs) {
            o->update(responseServerPush, allPlayers);
        }
    }
    
    void CmdRollDice::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdRollDice cmd;
        cmd.execute(match, msg, obs);
    }

    void CmdRollDice::runTests(Match* match, const Message& msg) {
        // Is it the player's turn?
        if (match->getCurrentPlayerID() != msg.clientID) {
            std::cout << "NOT_YOUR_TURN: Current " << match->getCurrentPlayerID() << " vs Msg " << msg.clientID << std::endl;
            throw std::runtime_error("NOT_YOUR_TURN");
        }

        // Did the player already roll the dice?
        if (match->hasRolledDice(msg.clientID)) {
            throw std::runtime_error("INVALID_ACTION");
        }
    }

    void CmdRollDice::applyConsequences(Match* match, int clientID, int d1, int d2, int* outCardID) {
        bool isDouble = (d1 == d2);

        // Jail Logic
        if (match->isPlayerInJail(clientID)) {
            match->incrementTurnsInJail(clientID); 

            if (isDouble) {
                match->releasePlayerFromJail(clientID);
                // In Monopoly, rolling doubles to escape jail does NOT grant an extra turn.
                match->setRolledDice(clientID, true);
            } else {
                if (match->getTurnsInJail(clientID) >= 3) {
                    match->removePlayerMoney(clientID, 50);
                    match->releasePlayerFromJail(clientID);
                } else {
                    match->setRolledDice(clientID, true);
                    return;
                }
            }
        }

        // Speeding Logic (3 consecutive doubles)
        if (isDouble) {
            match->incrementDoubleCount(clientID);
            if (match->getDoubleCount(clientID) == 3) {
                match->sendPlayerToJail(clientID);
                match->setRolledDice(clientID, true);
                return; // Go to jail directly, do not pass GO.
            }
        } else {
            match->resetDoubleCount(clientID);
        }

        // Movement and Passing GO
        int oldPos = match->getPlayerPosition(clientID);
        int newPos = (oldPos + d1 + d2) % 40; // 40 tiles on the board
        match->setLastDiceRoll(d1 + d2);  // requis pour UtilityTile::getCurrentRent
        match->setPlayerPosition(clientID, newPos);

        if (newPos < oldPos) {
            // Passed GO! Add money
            match->addPlayerMoney(clientID, 200); 
        }

        // Tile Interaction
        enum ETileType tileType = match->getETileType(newPos);
        
        if (tileType == ETileType::CHANCE || tileType == ETileType::COMMUNITY_CHEST) {
            // Draw a random card
            (*outCardID) = match->randomCard(tileType);
            applyCardEffect(match, clientID, *outCardID);
        } else {
            if (tileType == ETileType::GO_TO_JAIL) {
                (*outCardID) = 10;
                match->sendPlayerToJail(clientID);
            } else if (tileType == ETileType::PROPERTY || tileType == ETileType::RAILROAD || tileType == ETileType::UTILITY) {
                (*outCardID) = newPos;
                int ownerID = match->getPropertyOwner(newPos);
                if (ownerID != -1 && ownerID != clientID) {
                    // Pay rent to the owner
                    int rent = match->calculateRent(newPos);
                    match->removePlayerMoney(clientID, rent);
                    match->addPlayerMoney(ownerID, rent);
                }
            }
        }

        // Post-Roll Status
        if (!isDouble) {
            // Player cannot roll again
            match->setRolledDice(clientID, true);
        }
    }

    void CmdRollDice::applyCardEffect(Match* match, int clientID, int cardID) {
        switch (cardID) {
            // CHANCE CARDS (100+)
            case 100: // Advance to GO
                match->setPlayerPosition(clientID, 0);
                match->addPlayerMoney(clientID, 200);
                break;
            case 101: // Bank error in your favor
                match->addPlayerMoney(clientID, 200);
                break;
            case 102: // School fees
                match->removePlayerMoney(clientID, 150);
                break;
            case 103: // Get Out of Jail Free
                match->giveGetOutOfJailCard(clientID, cardID);
                break;
            case 104: // Go to Jail
                match->sendPlayerToJail(clientID);
                match->setRolledDice(clientID, true);
                break;

            // COMMUNITY CHEST CARDS (200+)
            case 200: // Inheritance
                match->addPlayerMoney(clientID, 100);
                break;
            case 201: // Life insurance
                match->addPlayerMoney(clientID, 100);
                break;
            case 202: // Hospital fees
                match->removePlayerMoney(clientID, 50);
                break;
            case 203: // Get Out of Jail Free
                match->giveGetOutOfJailCard(clientID, cardID);
                break;
            case 204: // Speeding fine
                match->removePlayerMoney(clientID, 15);
                break;

            default:
                break;
        }
    }

}
