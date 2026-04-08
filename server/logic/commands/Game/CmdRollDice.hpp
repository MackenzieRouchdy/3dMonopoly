#pragma once

#include "ICommand.hpp"

namespace Monopoly::Game {
    class CmdRollDice : public ICommand {
    public:
        void execute(Match& match, const Message& msg, std::vector<IObserver*> obs) override;
    
    private: 
        void applyConsequences(Match& match, int clientID, int d1, int d2, int& outCardID);
        void runTests(Match& match, const Message& msg);
    };
}
