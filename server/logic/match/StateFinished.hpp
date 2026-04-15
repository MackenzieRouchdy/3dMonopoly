#pragma once

#include "IMatchState.hpp"

class StateFinished : public IMatchState {
public:
    returnExecute canExecute(int mainID, int subID);
};
