#include "CmdReadyNextTurn.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Game {
    void CmdReadyNextTurn::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        try {
            // Mark this player as ready for the next turn
            match->setPlayerReadyForNextTurn(msg.clientID);

            // Check if ALL players in the game are ready
            if (match->isEveryoneReadyForNextTurn()) {
                // If everyone is ready, we broadcast the new turn information
                match->nextTurn();
                json payload = {
                    {"currentClientID", match->getCurrentPlayerID()}
                };
                json responseServerPush = MessageBuilder::buildServerPush(Codes::EventType::TURN_CHANGED, payload);

                // Send
                std::vector<int> allPlayers = match->getAllClientID();
                for (IObserver* o : obs) {
                    o->update(responseServerPush, allPlayers);
                }
            }
            // If not everyone is ready, we do nothing and wait for other players' packets.

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION READY NEXT TURN: " << e.what() << std::endl;

            // If there is an error
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::CANNOT_READY_NEXT_TURN);
            
            std::vector<int> asker = {msg.clientID};
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }
    
    void CmdReadyNextTurn::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdReadyNextTurn cmd;
        cmd.execute(match, msg, obs);
    }
}
