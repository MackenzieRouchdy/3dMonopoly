#include <UnitTest++/UnitTest++.h>

#include "Code.hpp"
#include "Match.hpp"
#include "GameState.hpp"

namespace {
static int nextUnitMatchId() {
    static int id = 14000;
    return id++;
}
}

SUITE(HouseUnitTests) {

    TEST(Test_House_Price_Is_Positive) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        CHECK(match.getHousePrice(39) > 0);
    }

    TEST(Test_Add_Houses_To_Property) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.setPropertyOwner(39, 1);
        match.addHouseToProperty(39, 4);

        CHECK_EQUAL(4, match.getPropertyHouseCount(39));
    }

    TEST(Test_Houses_Increase_Rent) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.setPropertyOwner(39, 1);

        int rentBefore = match.calculateRent(39);

        match.addHouseToProperty(39, 4);

        int rentAfter = match.calculateRent(39);

        CHECK(rentAfter > rentBefore);
    }

    TEST(Test_Valid_Property_For_House) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        CHECK(match.isValidPropertyId(39));
    }
}
