#include "CmdRollDice.hpp"
#include "MatchManager.hpp"
#include "MessageBuilder.hpp"
#include "json.hpp"
#include "Code.hpp"
#include <iostream>
#include <cstdlib> // rand()

namespace Monopoly::Game {

    void CmdRollDice::execute(Match& match, Message& msg, std::vector<IObserver*> obs) {
        json responseServerPush;
        int d1 = 0, d2 = 0, cardID = -1;
        Match* targetMatch = nullptr;

        try {
            // Run the test
            targetMatch = runTests(msg);

            // Generate random dice values
            d1 = (std::rand() % 6) + 1;
            d2 = (std::rand() % 6) + 1;

            // Apply silent consequences to the server's internal state
            applyConsequences(targetMatch, msg.clientID, d1, d2, cardID);

            // Build the broadcast message (Server Push)
            json payload = {
                {"clientID", msg.clientID},
                {"dice1", d1},
                {"dice2", d2},
                {"card", cardID} // -1 if no card was drawn
            };

            responseServerPush = MessageBuilder::buildServerPush(DICE_ROLLED, payload);

        } catch (const std::exception& e) {
            // Send error ONLY to the player who asked
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, UNKNOWN_ERROR, e.what());
            std::vector<int> asker = {msg.clientID};
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
            return;
        }

        // Send the broadcast to all players in the match
        std::vector<int> allPlayers = targetMatch->getAllClientID();
        for (IObserver* o : obs) {
            o->update(responseServerPush, allPlayers);
        }
    }

    Match* CmdRollDice::runTests(Message& msg) {
        MatchManager* mm = MatchManager::getInstance();
        Match* m = mm->getMatchByClientID(msg.clientID);

        // Is the player in a match?
        if (m == nullptr) {
            throw std::runtime_error("NOT_IN_GAME"); //
        }

        // Is it the player's turn?
        if (m->getCurrentPlayerID() != msg.clientID) {
            throw std::runtime_error("NOT_YOUR_TURN"); //
        }

        // Did the player already roll the dice?
        if (m->hasRolledDice(msg.clientID)) {
            throw std::runtime_error("INVALID_ACTION"); //
        }

        return m;
    }

    void CmdRollDice::applyConsequences(Match* match, int clientID, int d1, int d2, int& outCardID) {
        bool isDouble = (d1 == d2);

        // --- Jail Logic ---
        if (match->isPlayerInJail(clientID)) {
            match->incrementTurnsInJail(clientID); 

            if (isDouble) {
                match->releasePlayerFromJail(clientID);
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

        if (match->isPlayerInJail(clientID)) {
            if (isDouble) {
                match->releasePlayerFromJail(clientID);
                // Note: The client will deduce the release because it receives the dice roll.
            } else {
                // Not a double, player stays in jail. End of logic.
                match->setRolledDice(clientID, true);
                return; 
            }
        }

        // --- Speeding Logic (3 consecutive doubles) ---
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

        // --- Movement and Passing GO ---
        int oldPos = match->getPlayerPosition(clientID);
        int newPos = (oldPos + d1 + d2) % 40; // 40 tiles on the board
        match->setPlayerPosition(clientID, newPos);

        if (newPos < oldPos) {
            // Passed GO! Add money
            match->addPlayerMoney(clientID, 200); 
        }

        // --- Tile Actions (Rent, Cards, Taxes) ---
        int tileType = match->getTileType(newPos);
        
        if (tileType == TILE::PROPERTY) { // Define TILE_PROPERTY in your code
            int ownerID = match->getPropertyOwner(newPos);
            if (ownerID != -1 && ownerID != clientID) {
                // Pay rent to the owner
                int rent = match->calculateRent(newPos);
                match->removePlayerMoney(clientID, rent);
                match->addPlayerMoney(ownerID, rent);
            }
        } else if (tileType == TILE::GO_TO_JAIL) {
            match->sendPlayerToJail(clientID);
        } else if (tileType == TILE::CHANCE || tileType == TILE::COMMUNITY_CHEST) {
            // Draw a random card
            outCardID = match->randomCard(tileType);
        }

        // --- End of action status ---
        if (!isDouble) {
            // Player cannot roll again
            match->setRolledDice(clientID, true);
        }
    }
}
