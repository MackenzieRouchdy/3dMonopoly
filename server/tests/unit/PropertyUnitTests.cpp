#include <UnitTest++/UnitTest++.h>

#include "Code.hpp"
#include "Match.hpp"
#include "GameState.hpp"

namespace {
static int nextUnitMatchId() {
    static int id = 11000;
    return id++;
}
}

SUITE(PropertyUnitTests) {

    TEST(Test_Property_Price_Is_Positive) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        CHECK(match.getPropertyPrice(9) > 0);
        CHECK(match.getPropertyPrice(39) > 0);
    }

    TEST(Test_Property_Owner_Can_Be_Set) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.setPropertyOwner(9, 1);

        CHECK_EQUAL(1, match.getPropertyOwner(9));
        CHECK(match.playerOwnsProperty(1, 9));
    }

    TEST(Test_Property_Invalid_Id_Is_Rejected) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        CHECK(!match.isValidPropertyId(-1));
        CHECK(!match.isValidPropertyId(1000));
    }

    TEST(Test_Property_Valid_Id_Is_Accepted) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        CHECK(match.isValidPropertyId(9));
        CHECK(match.isValidPropertyId(39));
    }

    TEST(Test_Player_On_Property) {
        Match match(nextUnitMatchId(), 1, "unit_owner", 1, 50, 1500);

        match.setPlayerPosition(1, 9);

        CHECK(match.isPlayerOnProperty(1, 9));
    }
}
