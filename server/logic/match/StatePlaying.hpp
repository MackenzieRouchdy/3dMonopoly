#pragma once

#include "IMatchState.hpp"

class StatePlaying : public IMatchState {
private:
    Codes::ErrorCode errorForGameCommand(int subID);

    returnExecute canExecuteJailChoice(int subID);
    returnExecute canExecuteBeforeRoll(int subID);
    returnExecute canExecuteAfterRoll(int subID);
public:
    returnExecute canExecute(const Match& match, int clientID, int mainID, int subID);
};
