#pragma once

#include "IMatchState.hpp"
#include "ICommand.hpp"

class StateWaiting : public IMatchState {
public:
    bool canExecute(ICommand* cmd);

};
