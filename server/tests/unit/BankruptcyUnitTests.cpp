#include <UnitTest++/UnitTest++.h>

#include "Code.hpp"
#include "Match.hpp"
#include "GameState.hpp"
#include "IPlayer.hpp"

namespace {
static int nextUnitMatchId() {
    static int id = 15000;
    return id++;
}
}

SUITE(BankruptcyUnitTests) {

    TEST(Test_Player_Becomes_Bankrupt_When_Money_Is_Zero) {
        IPlayer player(1, "unit_player", 1500);

        player.removeMoney(2000);

        CHECK(player.isBankrupt());
        CHECK_EQUAL(0, player.getMoney());
    }

    TEST(Test_Match_Player_Becomes_Inactive_When_Bankrupt) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.removePlayerMoney(1, 2000);

        CHECK(match.getGameState().getPlayer(1).isBankrupt());
        CHECK(!match.isPlayerActive(1));
    }

    TEST(Test_Player_Elimination_Flag_Can_Be_Set) {
        IPlayer player(1, "unit_player", 1500);

        CHECK(!player.getIsEliminated());

        player.setEliminated(true);

        CHECK(player.getIsEliminated());
    }

    TEST(Test_Elimination_Handled_Flag_Can_Be_Set) {
        IPlayer player(1, "unit_player", 1500);

        CHECK(!player.getIsEliminationHandled());

        player.setEliminationHandled(true);

        CHECK(player.getIsEliminationHandled());
    }
}
