#pragma once

#include "IMatchState.hpp"

class StateFinished : public IMatchState {
public:
    returnExecute canExecute(const Match& match, int mainID, int subID);
};
