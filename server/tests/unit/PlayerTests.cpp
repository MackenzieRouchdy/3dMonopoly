#include <UnitTest++/UnitTest++.h>
#include "../../models/player/IPlayer.hpp"

SUITE(PlayerSuite) {

    TEST(Test_01_ValeurInitiales) {
        IPlayer p(1, "mamadou", 0);
        CHECK_EQUAL(0,     p.getPosition());
        CHECK_EQUAL(0,     p.getMoney());
        CHECK_EQUAL(false, p.checkIfInJail());
        CHECK_EQUAL(0,     p.getDoubleCount());
        CHECK_EQUAL(false, p.getHasRolledDice());
        CHECK_EQUAL(0,     p.getJailTime());
        printf("[OK] Valeurs initiales correctes\n");
    }

    TEST(Test_02_AddMoney) {
        IPlayer p(1, "mamadou", 0);
        p.addMoney(1500);
        CHECK_EQUAL(1500, p.getMoney());
        p.addMoney(200);
        CHECK_EQUAL(1700, p.getMoney());
        printf("[OK] addMoney fonctionne correctement\n");
    }

    TEST(Test_03_RemoveMoney) {
        IPlayer p(1, "mamadou", 1500);
        p.removeMoney(200);
        CHECK_EQUAL(1300, p.getMoney());
        p.removeMoney(500);
        CHECK_EQUAL(800, p.getMoney());
        printf("[OK] removeMoney fonctionne correctement\n");
    }

    TEST(Test_04_SetGetPosition) {
        IPlayer p(1, "mamadou", 0);
        p.setPosition(7);
        CHECK_EQUAL(7, p.getPosition());
        p.setPosition(39);
        CHECK_EQUAL(39, p.getPosition());
        p.setPosition(0);
        CHECK_EQUAL(0, p.getPosition());
        printf("[OK] setPosition/getPosition fonctionnent correctement\n");
    }

    TEST(Test_05_PlaceInJail) {
        IPlayer p(1, "mamadou", 0);
        p.placeInJail();
        CHECK_EQUAL(true, p.checkIfInJail());
        CHECK_EQUAL(10,   p.getPosition());
        CHECK_EQUAL(0,    p.getJailTime());
        printf("[OK] placeInJail fonctionne correctement\n");
    }

    TEST(Test_06_FreeFromJail) {
        IPlayer p(1, "mamadou", 0);
        p.placeInJail();
        CHECK_EQUAL(true, p.checkIfInJail());
        p.freeFromJail();
        CHECK_EQUAL(false, p.checkIfInJail());
        printf("[OK] freeFromJail fonctionne correctement\n");
    }

    TEST(Test_07_IncrementTurnsInJail) {
        IPlayer p(1, "mamadou", 0);
        p.placeInJail();
        CHECK_EQUAL(0, p.getJailTime());
        p.incrementTurnsInJail();
        CHECK_EQUAL(1, p.getJailTime());
        p.incrementTurnsInJail();
        CHECK_EQUAL(2, p.getJailTime());
        p.incrementTurnsInJail();
        CHECK_EQUAL(3, p.getJailTime());
        printf("[OK] incrementTurnsInJail fonctionne correctement\n");
    }

    TEST(Test_08_DoubleCount) {
        IPlayer p(1, "mamadou", 0);
        CHECK_EQUAL(0, p.getDoubleCount());
        p.incrementDoubleCount();
        CHECK_EQUAL(1, p.getDoubleCount());
        p.incrementDoubleCount();
        CHECK_EQUAL(2, p.getDoubleCount());
        p.resetDoubleCount();
        CHECK_EQUAL(0, p.getDoubleCount());
        printf("[OK] incrementDoubleCount/resetDoubleCount fonctionnent\n");
    }

    TEST(Test_09_HasRolledDice) {
        IPlayer p(1, "mamadou", 0);
        CHECK_EQUAL(false, p.getHasRolledDice());
        p.setHasRolledDice(true);
        CHECK_EQUAL(true, p.getHasRolledDice());
        p.setHasRolledDice(false);
        CHECK_EQUAL(false, p.getHasRolledDice());
        printf("[OK] setHasRolledDice/getHasRolledDice fonctionnent\n");
    }

    TEST(Test_10_IsReady) {
        IPlayer p(1, "mamadou", 0);
        CHECK_EQUAL(false, p.checkIsReady());
        p.setIsReady();
        CHECK_EQUAL(true, p.checkIsReady());
        p.setNotReady();
        CHECK_EQUAL(false, p.checkIsReady());
        printf("[OK] setIsReady/checkIsReady fonctionnent\n");
    }

    TEST(Test_11_IsEliminated) {
        IPlayer p(1, "mamadou", 1500);
        CHECK_EQUAL(false, p.getIsEliminated());
        p.removeMoney(1501);
        CHECK_EQUAL(true,  p.getIsEliminated());
        CHECK_EQUAL(0,     p.getMoney());
        printf("[OK] isEliminated fonctionne correctement\n");
    }

    TEST(Test_12_Cards) {
        IPlayer p(1, "mamadou", 0);
        CHECK_EQUAL(0, (int)p.getCards().size());
        p.getCards().push_back(103);
        CHECK_EQUAL(1, (int)p.getCards().size());
        CHECK_EQUAL(103, p.getCards()[0]);
        p.getCards().push_back(203);
        CHECK_EQUAL(2, (int)p.getCards().size());
        printf("[OK] Gestion des cartes fonctionne correctement\n");
    }
}
