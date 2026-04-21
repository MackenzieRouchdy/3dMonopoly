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

#ifdef TEST_MODE
        static void setForcedDice(int d1, int d2) {
            forcedD1      = d1;
            forcedD2      = d2;
            hasForcedDice = true;
        }
        static void clearForcedDice() {
            hasForcedDice = false;
        }
#endif

    private:
#ifdef TEST_MODE
        static int  forcedD1;
        static int  forcedD2;
        static bool hasForcedDice;
#endif
        static void applyCardEffect(Match* match, int clientID, int cardID);
        static GameState::TurnPhase applyConsequences(Match* match, int clientID, int d1, int d2, int* outCardID);
    };
}
