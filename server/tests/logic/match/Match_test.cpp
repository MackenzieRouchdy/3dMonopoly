#include <UnitTest++.h>
#include "../../../logic/match/Match.hpp "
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

TEST(Match_Initialization) {
    Match match;
    
    CHECK_EQUAL(0, match.getGameState().getPlayerCount());
    
    MockCommand cmdStart(CommandType::START_MATCH, 1);
    CHECK_EQUAL(false, match.processCommand(cmdStart));
}

TEST(Match_AddPlayers) {
    Match match;
    
    match.addPlayer(10);
    match.addPlayer(20);
    
    CHECK_EQUAL(2, match.getGameState().getPlayerCount());
}

TEST(Match_StateTransition_ToPlaying) {
    Match match;
    match.addPlayer(1);
    match.addPlayer(2);

    MockCommand cmdStart(CommandType::START_MATCH, 1);
    CHECK_EQUAL(true, match.processCommand(cmdStart));
    
    MockCommand cmdRoll(CommandType::ROLL_DICE, 1);
    CHECK_EQUAL(true, match.processCommand(cmdRoll));
}
