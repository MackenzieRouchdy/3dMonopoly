#pragma once

#include "ICommand.hpp"

namespace Monopoly::Lobby {
    class CmdLeaveLobby : public ICommand {
    public:
        void execute(Match& match, Message& msg, std::vector<IObserver*> obs) override;
    };
}
