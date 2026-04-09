#pragma once

#include "IMatchState.hpp"
#include "ICommand.hpp"

class StatePlaying : public IMatchState {
public:
    bool canExecute(ICommand* cmd);
};
