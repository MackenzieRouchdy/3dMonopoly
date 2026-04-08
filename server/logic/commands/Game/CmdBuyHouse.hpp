#pragma once

#include "ICommand.hpp"

namespace Monopoly::Game {
    class CmdBuyHouse : public ICommand {
    public:
        void execute(Match& match, const Message& msg, std::vector<IObserver*> obs) override;
    };
}
