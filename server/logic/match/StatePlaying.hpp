#pragma once

#include "IMatchState.hpp"

class StatePlaying : public IMatchState {
public:
    returnExecute canExecute(const Match& match, int mainID, int subID);
};
