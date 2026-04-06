#include "CmdJoinLobby.hpp"
#include <iostream>
#include <algorithm>

namespace Monopoly::Lobby {
    void CmdCreateLobby::execute(Match& match, Message& msg, std::vector<IObserver*> obs) {
        json response;

        try {
            MatchManager* mm = MatchManager::getInstance();

            // If the player is in any match
            Match* m = mm->getMatchByClientID(msg.clientID);
            if (m != nullptr) {
                throw std::runtime_error("Already in the match");
            }

            // Join a Match
            int matchID = m->addPlayer(msg.data["matchID"], msg.data["clientID"], msg.data["username"]);
            if (matchID == MATCH_NOT_FOUND) {
                throw std::runtime_error("Error to join a match");
            }

            // Response
            json data = {{"matchID", matchID}};
            response = MessageBuilder::buildResponse(msg.mainID, msg.subID, data);

            // Send the Response to other player
            json payload = {
                {"clientID" : msg->clientID},
                {"username" : msg->data["username"]}
            };
            json reponseServerPush = MessageBuilder::buildServerPush(LOBBY_PLAYER_JOINED, payload);

            std::vector<int> recipient = m->getAllClientID();
            auto it = std::find(recipient.begin(), recipient.end(), msg->clientID);
            if (it != recipient.end())
                recipient.erase(it);

            for (IObserver* o : obs) {
                o->update(response, recipient);
            }


        } catch (const std::exceotion& e) {
            // Response
            response = MessageBuilder::buildError(msg.mainID, msg.subID, IMPOSSIBLE_TO_JOIN, e.what());
        }

        // Send Response
        std::vector<int> recipient = {msg.clientID};
        for (IObserver* o : obs) {
            o->update(response, recipient);
        }
    }
}
