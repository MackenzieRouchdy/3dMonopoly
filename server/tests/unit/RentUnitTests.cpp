#include <UnitTest++/UnitTest++.h>

#include "Code.hpp"
#include "Match.hpp"
#include "GameState.hpp"

namespace {
static int nextUnitMatchId() {
    static int id = 12000;
    return id++;
}
}

SUITE(RentUnitTests) {

    TEST(Test_Street_Rent_Is_Positive) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.setPropertyOwner(9, 1);

        CHECK(match.calculateRent(9) > 0);
    }

    TEST(Test_Station_Rent_Is_Positive) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.setPropertyOwner(15, 1);

        CHECK(match.calculateRent(15) > 0);
    }

    TEST(Test_Utility_Rent_Uses_Last_Dice_Roll) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.setPropertyOwner(12, 1);
        match.setLastDiceRoll(8);

        CHECK(match.calculateRent(12) > 0);
    }

    TEST(Test_Houses_Increase_Rent) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.setPropertyOwner(39, 1);

        int rentWithoutHouse = match.calculateRent(39);

        match.addHouseToProperty(39, 4);

        int rentWithHouses = match.calculateRent(39);

        CHECK(rentWithHouses > rentWithoutHouse);
    }
}
