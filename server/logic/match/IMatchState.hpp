#pragma once

#include "ICommand.hpp"

class IMatchState {
public:
    virtual bool canExecute(ICommand* cmd) = 0;
};
