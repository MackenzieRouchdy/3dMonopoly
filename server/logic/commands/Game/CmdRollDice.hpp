#pragma once

#include "Match.hpp"
#include "Message.hpp"
#include "IObserver.hpp"
#include "ICommand.hpp"

namespace Monopoly::Game {
    class CmdRollDice : public ICommand {
    public:
        void execute(Match* match, const Message& msg, std::vector<IObserver*> obs);
        
        static void run(Match* match, const Message& msg, std::vector<IObserver*> obs);
    
    private: 
        static void applyCardEffect(Match* match, int clientID, int cardID);
        static GameState::TurnPhase applyConsequences(Match* match, int clientID, int d1, int d2, int* outCardID);
        static void runTests(Match* match, const Message& msg);
    };
}
