#include <UnitTest++.h>
#include "../../models/Player.hpp"

#define MONEY_INIT 1500

TEST (Player_Initialization) {
    Player p(0);

    CHECK_EQUAL(p.id, 0);
    CHECK_EQUAL(p.money, 1500);
    CHECK_EQUAL(p.position, 0);
}

TEST (Player_Move) {
    Player p(1);

    CHECK_EQUAL(p.id, 1);
    CHECK_EQUAL(p.money, 1500);
    CHECK_EQUAL(p.position, 0);
    
    p.move(10);
    CHECK_EQUAL(p.position, 10);

    p.move(29);
    CHECK_EQUAL(p.position, 39);

    p.move(1);
    CHECK_EQUAL(p.position, 0);
}

TEST (Player_Transaction) {
    Player p(2);

    CHECK_EQUAL(p.id, 2);
    CHECK_EQUAL(p.money, 1500);
    CHECK_EQUAL(p.position, 0);

    p.addMoney(200);
    CHECK_EQUAL(p.money, MONEY_INIT + 200);
    p.addMoney(300);
    CHECK_EQUAL(p.money, MONEY_INIT + 500);
    p.addMoney(100);
    CHECK_EQUAL(p.money, MONEY_INIT + 600);

    p.removeMoney(200);
    CHECK_EQUAL(p.money, MONEY_INIT + 400);
    p.removeMoney(300);
    CHECK_EQUAL(p.money, MONEY_INIT + 100);
    p.removeMoney(100);
    CHECK_EQUAL(p.money, MONEY_INIT);
}
