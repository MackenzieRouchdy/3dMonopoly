#pragma once

#include "ICommand.hpp"

namespace Monopoly::Game {
    class CmdReadyNextTurn : public ICommand {
    public:
        void execute(Match& match, Message& msg, std::vector<IObserver*> obs) override;
    };
}
