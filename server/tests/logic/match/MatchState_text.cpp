#include <UnitTest++.h>

#include "../../../logic/match/StateFinished.hpp"
#include "../../../logic/match/StatePlaying.hpp"
#include "../../../logic/match/StateWaiting.hpp"
#include "../../../logic/commands/ICommand.hpp"

class MockCommand : public ICommand {
private:
    CommandType type;
    int playerID;
public:
    MockCommand(CommandType t, int pID) : type(t), playerID(pID) {}

    CommandType getType() const override { return type; }
    void execute(GameState& state) override {}
}

TEST (StateWaiting_Rules) {
    StateWaiting stateWaiting;
    GameState gameState;

    // Action 1 : START_MATCH
    MockCommand cmdStart(CommandType::START_MATCH, 1);
    CHECK_EQUAL(true, stateWaiting.processCommand(cmdStart, gameState));

    // Action 2 : ROLL_DICE
    MockCommand cmdRoll(CommandType::ROLL_DICE, 1);
    CHECK_EQUAL(false, stateWaiting.processCommand(cmdRoll, gameState));
}

TEST (StatePlaying_Rules) {
    StatePlaying statePlaying;
    GameState gameState;

    // Action 1 : START_MATCH
    MockCommand cmdStart(CommandType::START_MATCH, 1);
    CHECK_EQUAL(false, statePlaying.processCommand(cmdStart, gameState));

    // Action 2 : ROLL_DICE
    MockCommand cmdRoll(CommandType::ROLL_DICE, 1);
    CHECK_EQUAL(true, stateWaiting.processCommand(cmdRoll, gameState));

    // Action 3 : ROLL_DICE
    MockCommand cmdRollPlayer2(CommandType::ROLL_DICE, 2);
    CHECK_EQUAL(false, statePlaying.processCommand(cmdRollPlayer2, gameState));
}

TEST (StateFinished_Rules) {
    StateFinished stateFinished;
    GameState gameState;

    // Action 1 : ROLL_DICE
    MockCommand cmdRoll(CommandType::ROLL_DICE, 1);
    CHECK_EQUAL(false, stateFinished.processCommand(cmdRoll, gameState));

    // Action 2 : END_TURN
    MockCommand cmdEnd(CommandType::END_TURN, 1);
    CHECK_EQUAL(false, stateFinished.processCommand(cmdEnd, gameState));
}
