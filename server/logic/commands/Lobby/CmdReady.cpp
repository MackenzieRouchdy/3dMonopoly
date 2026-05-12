#include "CmdReady.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Lobby {
    void CmdReady::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdReady] Client " << msg.clientID << " is ready with class ID: " << msg.data["classID"] << std::endl;
        try {
            int classID = msg.data.contains("classID") ? msg.data["classID"].get<int>() : 0;
            match->setPlayerClass(msg.clientID, classID);
            match->setPlayerReady(msg.clientID);

            json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, json::object());

            json payload = {
                {"clientID", msg.clientID}
            };

            json responseServerPush =
                MessageBuilder::buildServerPush(Codes::EventType::ET_READY, payload);

            std::vector<int> allPlayers = match->getAllClientID();
            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(response, asker);
                o->update(responseServerPush, allPlayers);
            }

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION READY: " << e.what() << std::endl;

            json errorResponse = MessageBuilder::buildError(
                msg.mainID,
                msg.subID,
                Codes::ErrorCode::IMPOSSIBLE_TO_BE_READY
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }

    void CmdReady::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdReady cmd;
        cmd.execute(match, msg, obs);
    }
}
