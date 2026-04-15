#pragma once

#include "IMatchState.hpp"

class StateWaiting : public IMatchState {
public:
    returnExecute canExecute(int mainID, int subID);

};
