#include <UnitTest++/UnitTest++.h>

#include "Code.hpp"
#include "Match.hpp"
#include "GameState.hpp"
#include "IPlayer.hpp"

namespace {
static int nextUnitMatchId() {
    static int id = 16000;
    return id++;
}
}

SUITE(GameEndUnitTests) {

    TEST(Test_Game_Not_Finished_With_Several_Active_Players) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.addPlayer(2, "unit_player_2");

        CHECK(!match.isGameFinishedCondition());
    }

    TEST(Test_Game_Finished_When_Only_One_Player_Remains_Active) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.addPlayer(2, "unit_player_2");
        match.addPlayer(3, "unit_player_3");

        match.removePlayerMoney(2, 2000);
        match.removePlayerMoney(3, 2000);

        CHECK(match.isPlayerActive(1));
        CHECK(!match.isPlayerActive(2));
        CHECK(!match.isPlayerActive(3));

        CHECK(match.isGameFinishedCondition());
    }

    TEST(Test_Player_Rank_And_NetWorth_Can_Be_Set) {
        IPlayer player(1, "unit_player", 1500);

        player.setRank(1);
        player.setNetWorth(2500);

        CHECK_EQUAL(1, player.getRank());
        CHECK_EQUAL(2500, player.getNetWorth());
    }

    TEST(Test_Player_Left_Game_Flag_Can_Be_Set) {
        IPlayer player(1, "unit_player", 1500);

        CHECK(!player.getHasLeftGame());

        player.setLeftGame(true);

        CHECK(player.getHasLeftGame());
    }
}
