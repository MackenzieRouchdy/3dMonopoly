#include "EndGameController.hpp"
#include "MatchManager.hpp"
#include "CmdLeave.hpp"
#include "Code.hpp"
#include <iostream>
#include <vector>
#include "IMatchState.hpp"
#include "MessageBuilder.hpp"

EndGameController::EndGameController(std::vector<IObserver*> obs) : IController(obs) {
    handlers.resize(2, nullptr);

    handlers[Codes::SubID::EndGame::LEAVE_MATCH] = &Monopoly::EndGame::CmdLeave::run;
}

void EndGameController::handler(const Message& msg) {
    std::cout << "[EndGameController] Handling message SubID: " << msg.subID << " from Client: " << msg.clientID << std::endl;
    if (msg.subID < 0 || 1 < msg.subID) {
        std::cerr << "[EndGameController] Error: SubID hors limites (" << msg.subID << ")\n";
        return;
    }

    commandFunc func = handlers[msg.subID];
    if (func == nullptr) {
        std::cerr << "[GameController] Error: no handler for subID " << msg.subID << "\n";
        return;
    }

    MatchManager* mm = MatchManager::getInstance();
    Match* currentMatch = mm->getMatchByClientID(msg.clientID);

    if (currentMatch == nullptr) {
        std::cerr << "[EndGameController] Match not found for client " << msg.clientID << std::endl;
        json errorResponse = MessageBuilder::buildError(
            msg.mainID, msg.subID, Codes::ErrorCode::UNKNOWN_ERROR
        );
        std::vector<int> asker = {msg.clientID};
        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }
        return;
    }

    returnExecute returnResult = currentMatch->getState().canExecute(*currentMatch, msg);

    if (returnResult.ok) {
        std::cout << "[EndGameController] Command execution OK for SubID: " << msg.subID << std::endl;
        func(currentMatch, msg, obs);
    } else {
        std::cerr << "[EndGameController] Command execution FAILED for SubID: " << msg.subID << " - Error: " << returnResult.error << std::endl;
        json errorResponse = MessageBuilder::buildError(
            msg.mainID, msg.subID, returnResult.error
        );
        std::vector<int> asker = {msg.clientID};
        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }
    }

}
