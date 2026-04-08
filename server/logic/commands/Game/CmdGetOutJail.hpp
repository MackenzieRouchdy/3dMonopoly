#pragma once

#include "ICommand.hpp"

namespace Monopoly::Game {
    class CmdGetOutJail : public ICommand {
    public:
        void execute(Match& match, const Message& msg, std::vector<IObserver*> obs) override;
    };
}
