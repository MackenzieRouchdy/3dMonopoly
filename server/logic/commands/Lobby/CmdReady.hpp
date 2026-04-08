#pragma once

#include "ICommand.hpp"

namespace Monopoly::Lobby {
    class CmdReady : public ICommand {
    public:
        void execute(Match& match, const Message& msg, std::vector<IObserver*> obs) override;
    };
}
