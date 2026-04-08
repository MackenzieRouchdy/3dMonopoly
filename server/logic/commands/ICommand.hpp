#pragma once

#include "Match.hpp"
#include "Message.hpp"
#include <vector>

class ICommand {
public:
    virtual void execute(Match& match, const Message& msg, std::vector<IObserver*> server) = 0;
    virtual ~ICommand() = default;
};
