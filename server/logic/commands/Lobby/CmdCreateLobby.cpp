#include "CmdCreateLobby.hpp"
#include "MatchManager.hpp"
#include "MessageBuilder.hpp"
#include "json.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Lobby {
    void CmdCreateLobby::execute(Match& match, Message& msg, std::vector<IObserver*> obs) {
        json response;

        try {
            MatchManager* mm = MatchManager::getInstance();

            // If the player is in any match
            Match* m = mm->getMatchByClientID(msg.clientID);
            if (m != nullptr) {
                throw std::runtime_error("ALREADY_IN_LOBBY");
            }

            // Create a Match
            int matchID = mm->createMatch();

            // Response
            json data = {{"matchID", matchID}};
            response = MessageBuilder::buildResponse(msg.mainID, msg.subID, data);

        } catch(const std::exception& e ) {
            // Response
            response = MessageBuilder::buildError(msg.mainID, msg.subID, UNACLE_CREATE_LOBBY, e.what());
        }

        // Send Response
        std::vector<int> recipient = {msg.clientID};
        for (IObserver* o : obs) {
            o->update(response, recipient);
        }
    }
}
