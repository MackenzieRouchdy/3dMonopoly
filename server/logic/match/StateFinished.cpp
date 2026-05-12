#include "StateFinished.hpp"
#include "Match.hpp"
#include "Message.hpp"

Codes::ErrorCode StateFinished::errorForEndGameCommand(int subID) {
    switch (subID) {
    case Codes::SubID::EndGame::LEAVE_MATCH:
        return Codes::ErrorCode::CANNOT_LEAVE_ENDGAME;
    default:
        return Codes::ErrorCode::UNKNOWN_ERROR;
    }
}

returnExecute StateFinished::canExecute(const Match& match, const Message& msg) {
    if (msg.mainID != Codes::MainID::END_GAME) {
        return returnExecute::failure(Codes::ErrorCode::UNKNOWN_ERROR);
    }

    switch (msg.subID) {
        case Codes::SubID::EndGame::LEAVE_MATCH:
            return canLeaveEndGame(match, msg.clientID);
        default:
            return returnExecute::failure(errorForEndGameCommand(msg.subID));
    }
}

returnExecute StateFinished::canLeaveEndGame(const Match& match, int playerId) const {
    if (!match.hasPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_LEAVE_ENDGAME);
    }

    return returnExecute::success();
}