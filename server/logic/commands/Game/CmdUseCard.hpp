#pragma once

#include "ICommand.hpp"

namespace Monopoly::Game {
    class CmdUseCard : public ICommand {
    public:
        void execute(Match& match, Message& msg, std::vector<IObserver*> obs) override;
    };
}
