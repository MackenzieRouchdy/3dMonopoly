#pragma once

#include "IMatchState.hpp"
#include "ICommand.hpp"

class StateFinished : public IMatchState {
public:
    bool canExecute(ICommand* cmd);
};
