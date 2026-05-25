#include <UnitTest++/UnitTest++.h>

#include "Code.hpp"
#include "Match.hpp"
#include "MatchManager.hpp"
#include "GameState.hpp"
#include "IPlayer.hpp"

namespace {
static int nextUnitMatchId() {
    static int id = 10000;
    return id++;
}
}

SUITE(MatchUnitTests) {

    TEST(Test_MatchManager_Instance_Exists) {
        MatchManager* mm = MatchManager::getInstance();

        CHECK(mm != nullptr);
    }

    TEST(Test_Match_Created_With_Owner) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        CHECK(match.hasPlayer(1));
        CHECK_EQUAL(1, match.getOwnerID());
        CHECK_EQUAL(1, match.getMapID());
        CHECK_EQUAL(50, match.getNumberTurn());
        CHECK_EQUAL(1500, match.getMoneyStart());
        CHECK_EQUAL(1500, match.getPlayerMoney(1));
    }

    TEST(Test_Match_Add_Player) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        bool added = match.addPlayer(2, "unit_player_2");

        CHECK(added);
        CHECK(match.hasPlayer(2));
        CHECK_EQUAL(1500, match.getPlayerMoney(2));
    }

    TEST(Test_Match_Player_Position_Can_Be_Set) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.setPlayerPosition(1, 9);

        CHECK_EQUAL(9, match.getPlayerPosition(1));
    }

    TEST(Test_Match_Player_Money_Can_Be_Changed) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.addPlayerMoney(1, 200);
        CHECK_EQUAL(1700, match.getPlayerMoney(1));

        match.removePlayerMoney(1, 300);
        CHECK_EQUAL(1400, match.getPlayerMoney(1));
    }
}
