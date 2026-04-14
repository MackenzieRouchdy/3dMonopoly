#pragma once

#include "IMatchState.hpp"

class StateWaiting : public IMatchState {
public:
    bool canExecute(int mainID, int subID);

};
