#include "CmdEndTurn.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {
    void CmdEndTurn::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        json responseServerPush;

        try {
            // Test if it is really their turn
            if (match->getCurrentPlayerID() != msg.clientID) {
                std::cout << "DEBUG FAIL: NOT_YOUR_TURN. Current: " << match->getCurrentPlayerID() << " MsgClient: " << msg.clientID << std::endl;
                throw std::runtime_error("NOT_YOUR_TURN");
            }

            // Optional but recommended: Check if the player has actually rolled the dice
            // You cannot end your turn if you haven't played!
            if (!match->hasRolledDice(msg.clientID)) {
                std::cout << "DEBUG FAIL: NOT_ROLLED_DICE." << std::endl;
                throw std::runtime_error("INVALID_ACTION"); //
            }

            // Build the broadcast message
            json payload = {
                {"clientID", msg.clientID}
            };
            responseServerPush = MessageBuilder::buildServerPush(Codes::SubID::EventType::END_TURN, payload);

            // Get all players in the match & Broadcast to everyone in the match
            std::vector<int> allPlayers = match->getAllClientID();
            for (IObserver* o : obs) {
                o->update(responseServerPush, allPlayers);
            }

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION END TURN: " << e.what() << std::endl;
            // If there is an error
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::CANNOT_END_TURN);
            std::vector<int> asker = {msg.clientID};
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }
    
    void CmdEndTurn::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdEndTurn cmd;
        cmd.execute(match, msg, obs);
    }
}
