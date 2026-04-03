#pragma once

#include "Match.hpp"
#include "Message.hpp"
#include <vector>

class ICommand {
public:
    virtual void execute(Match& match, Message& msg, std::vector<IObserver*> obs) = 0;
    virtual ~ICommand() = default;
};
