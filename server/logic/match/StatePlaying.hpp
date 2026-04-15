#pragma once

#include "IMatchState.hpp"

class StatePlaying : public IMatchState {
public:
    returnExecute canExecute(int mainID, int subID);
};
