#include <UnitTest++.h>
#include "../../core/MatchManager.hpp"
#include "../../core/Match.hpp"

TEST(MatchManager_CreateMatch) {
    MatchManager manager;

    int matchId1 = manager.createMatch();
    int matchId2 = manager.createMatch();

    CHECK(matchId1 >= 0);
    CHECK(matchId2 >= 0);
    CHECK(matchId1 != matchId2); 
}

TEST(MatchManager_GetMatch) {
    MatchManager manager;
    int matchId = manager.createMatch();
    
    Match* match = manager.getMatch(matchId);
    CHECK(match != nullptr); 
    
    Match* ghostMatch = manager.getMatch(9999);
    CHECK(ghostMatch == nullptr);
}

TEST(MatchManager_JoinMatch) {
    MatchManager manager;
    int matchId = manager.createMatch();
    
    bool success = manager.joinMatch(matchId, 42);
    CHECK_EQUAL(true, success);
    
    Match* match = manager.getMatch(matchId);
    CHECK_EQUAL(1, match->getGameState().getPlayerCount());
    
    bool fail = manager.joinMatch(9999, 99);
    CHECK_EQUAL(false, fail);
}
