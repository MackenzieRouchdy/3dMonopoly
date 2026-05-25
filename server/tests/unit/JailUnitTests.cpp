#include <UnitTest++/UnitTest++.h>

#include "Code.hpp"
#include "Match.hpp"
#include "GameState.hpp"

namespace {
static int nextUnitMatchId() {
    static int id = 13000;
    return id++;
}
}

SUITE(JailUnitTests) {

    TEST(Test_Send_Player_To_Jail) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.sendPlayerToJail(1);

        CHECK(match.isPlayerInJail(1));
        CHECK_EQUAL(10, match.getPlayerPosition(1));
    }

    TEST(Test_Release_Player_From_Jail) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.sendPlayerToJail(1);
        match.releasePlayerFromJail(1);

        CHECK(!match.isPlayerInJail(1));
    }

    TEST(Test_Turns_In_Jail_Can_Increase) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.sendPlayerToJail(1);

        int before = match.getTurnsInJail(1);

        match.incrementTurnsInJail(1);

        CHECK_EQUAL(before + 1, match.getTurnsInJail(1));
    }

    TEST(Test_Player_Can_Attempt_Jail_Roll_When_In_Jail) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.sendPlayerToJail(1);

        CHECK(match.canPlayerAttemptJailRoll(1));
    }
}
