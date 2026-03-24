#pragma once

#include "Match.hpp"

class ICommand {
public:
    virtual void execute(Match& match) = 0;
    virtual ~ICommand() = default;
};
