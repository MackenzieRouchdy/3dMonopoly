#pragma once

#include "IMatchState.hpp"

class StateWaiting : public IMatchState {
public:
    returnExecute canExecute(const Match& match, int mainID, int subID);

};
