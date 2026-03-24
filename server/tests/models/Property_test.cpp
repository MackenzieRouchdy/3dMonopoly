#include <UnitTest++.h>
#include "../../models/Property.hpp"

#define MONEY_INIT 1500

TEST (Property_Initialization) {
    Property p(1);
    CHECK_EQUAL(p.index, 1);
    CHECK_EQUAL(p.ownerId, -1);
}

TEST (Property_Owner) {
    Property p(2);
    CHECK_EQUAL(p.index, 2);
    CHECK_EQUAL(p.ownerId, -1);

    p.setOwner(42);
    CHECK_EQUAL(p.ownerId, 42);

    p.setOwner(24);
    CHECK_EQUAL(p.ownerId, 24);
}
