#pragma once

#include "ICommand.hpp"

namespace Monopoly::Lobby {
    class CmdReadyNextTurn : public ICommand {
    public:
        void execute(Match& match, Message& msg, std::vector<IObserver*> obs) override;
    };
}
