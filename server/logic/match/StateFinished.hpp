#pragma once

#include "IMatchState.hpp"

class StateFinished : public IMatchState {
private:
    Codes::ErrorCode errorForGameCommand(int id);
public:
    returnExecute canExecute(const Match& match, int ClientID, int mainID, int subID);
};
