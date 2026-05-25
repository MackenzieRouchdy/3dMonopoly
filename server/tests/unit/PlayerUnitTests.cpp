#include <UnitTest++/UnitTest++.h>

#include "Code.hpp"
#include "IPlayer.hpp"

SUITE(PlayerUnitTests) {

    TEST(Test_Player_Basic_Data) {
        IPlayer player(1, "unit_player", 1500);

        CHECK_EQUAL(1, player.getId());
        CHECK_EQUAL("unit_player", player.getName());
        CHECK_EQUAL(1500, player.getMoney());
        CHECK_EQUAL(0, player.getPosition());
    }

    TEST(Test_Player_Money_Add_And_Remove) {
        IPlayer player(1, "unit_player", 1500);

        player.addMoney(200);
        CHECK_EQUAL(1700, player.getMoney());

        player.removeMoney(500);
        CHECK_EQUAL(1200, player.getMoney());
    }

    TEST(Test_Player_Bankruptcy_When_Money_Reaches_Zero) {
        IPlayer player(1, "unit_player", 1500);

        player.removeMoney(2000);

        CHECK(player.isBankrupt());
        CHECK_EQUAL(0, player.getMoney());
    }

    TEST(Test_Player_Jail_State) {
        IPlayer player(1, "unit_player", 1500);

        CHECK(!player.checkIfInJail());

        player.placeInJail();

        CHECK(player.checkIfInJail());
        CHECK_EQUAL(10, player.getPosition());

        player.freeFromJail();

        CHECK(!player.checkIfInJail());
    }

    TEST(Test_Player_Class_Can_Be_Set) {
        IPlayer player(1, "unit_player", 1500);

        player.setPlayerClass(Codes::PlayerClass::THIEF);
        CHECK_EQUAL(Codes::PlayerClass::THIEF, player.getPlayerClass());

        player.setPlayerClass(Codes::PlayerClass::LUCKY);
        CHECK_EQUAL(Codes::PlayerClass::LUCKY, player.getPlayerClass());

        player.setPlayerClass(Codes::PlayerClass::GREEDY);
        CHECK_EQUAL(Codes::PlayerClass::GREEDY, player.getPlayerClass());
    }
}
