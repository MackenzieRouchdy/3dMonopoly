#pragma once

#include "IMatchState.hpp"

class StateFinished : public IMatchState {
private:
    Codes::ErrorCode errorForEndGameCommand(int id);
    returnExecute canLeaveEndGame(const Match& match, int playerId) const;

public:
    returnExecute canExecute(const Match& match, const Message& msg);
};
