#pragma once

#include "IMatchState.hpp"

class StatePlaying : public IMatchState {
public:
    bool canExecute(int mainID, int subID);
};
