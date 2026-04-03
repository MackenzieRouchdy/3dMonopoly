#pragma once

#include "ICommand.hpp"

namespace Monopoly::Lobby {
    class CmdCreateLobby : public ICommand {
    public:
        void execute(Match& match, Message& msg, std::vector<IObserver*> obs) override;
    };
}
