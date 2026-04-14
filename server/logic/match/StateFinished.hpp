#pragma once

#include "IMatchState.hpp"

class StateFinished : public IMatchState {
public:
    bool canExecute(int mainID, int subID);
};
