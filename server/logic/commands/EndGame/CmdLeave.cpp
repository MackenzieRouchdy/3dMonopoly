#include "CmdLeave.hpp"
#include "MatchManager.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::EndGame {

    void CmdLeave::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdLeave] Client " << msg.clientID << " leaving endgame" << std::endl;

        try {
            match->removePlayer(msg.clientID);
            MatchManager::getInstance()->removeClient(msg.clientID);

            // If there are zero players left, remove the match.
            if (match->getPlayers().size() == 0) {
                MatchManager* mm = MatchManager::getInstance();
                mm->deleteMatch(msg.data.at("matchID"));
            }

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION LEAVE ENDGAME: " << e.what() << std::endl;

            json errorResponse = MessageBuilder::buildError(
                msg.mainID,
                msg.subID,
                Codes::ErrorCode::CANNOT_LEAVE_ENDGAME
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }

    void CmdLeave::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdLeave cmd;
        cmd.execute(match, msg, obs);
    }

}
