#include "CmdJoinLobby.hpp"
#include "MatchManager.hpp"
#include <iostream>
#include <algorithm>

namespace Monopoly::Lobby {
    void CmdCreateLobby::execute(Match& match, Message& msg, std::vector<IObserver*> obs) {
        json response;
        bool joinSuccess = false;

        try {
            MatchManager* mm = MatchManager::getInstance();

            // 1. Check if the player are already in a match
            if (mm->getMatchByClientID(msg.clientID) != nullptr) {
                throw std::runtime_error("Already in a match");
            }

            // If the player is in any match
            Match* m = mm->getMatchByMatchID(msg.data["matchID"]);
            if (m == nullptr) {
                throw std::runtime_error("Already in the match");
            }

            // Join a Match
            m->addPlayer(msg.data["matchID"], msg.data["clientID"], msg.data["username"]);

            // Response
            json data = {
                {"mapID", targetMatch->getMapID()},
                {"numberTurn", targetMatch->getNumberTurn()},
                {"moneyStart", targetMatch->getMoneyStart()},
                {"players", targetMatch->getPlayersJSON()}
            };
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
            
            joinSuccess = true;

        } catch (const std::exceotion& e) {
            // Response
            response = MessageBuilder::buildError(msg.mainID, msg.subID, IMPOSSIBLE_TO_JOIN, e.what());
        }

        // Send Response
        std::vector<int> recipient = {msg.clientID};
        for (IObserver* o : obs) {
            std::vector<int> recipient = {msg.clientID};
            o->update(response, recipient);

            if (joinSuccess && !otherPlayers.empty()) {
                o->update(responseServerPush, otherPlayers);
            }
        }
    }
}
