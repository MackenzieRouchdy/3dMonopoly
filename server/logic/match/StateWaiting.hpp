#pragma once

#include "IMatchState.hpp"

class StateWaiting : public IMatchState {
private:
    Codes::ErrorCode errorForLobbyCommand(int subID);
    Codes::ErrorCode errorForGameCommand(int subID);
public:
    returnExecute canExecute(const Match& match, int clientID, int mainID, int subID);

};