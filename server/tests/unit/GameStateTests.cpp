#include <UnitTest++/UnitTest++.h>
#include "GameState.hpp"
#include "IPlayer.hpp"

static GameState* makeGameState() {
    GameState* gs = new GameState();
    gs->addPlayer(10, "Alice", 1500, 0);
    gs->addPlayer(20, "Bob", 1500, 0);
    gs->setCurrentPlayerID(10);
    return gs;
}

SUITE(GameStateTests) {

    TEST(AddPlayer_NbJoueursCorrect) {
        GameState* gs = new GameState();
        gs->addPlayer(10, "Alice", 1500, 0);
        gs->addPlayer(20, "Bob", 1500, 0);
        CHECK_EQUAL(2, gs->getPlayerCount());
        delete gs;
    }

    TEST(AddPlayer_ArgentInitialCorrect) {
        GameState* gs = new GameState();
        gs->addPlayer(10, "Alice", 1500, 0);
        CHECK_EQUAL(1500, gs->getPlayer(10).getMoney());
        delete gs;
    }

    TEST(RemovePlayer_NbJoueursDiminue) {
        GameState* gs = makeGameState();
        gs->removePlayer(20);
        CHECK_EQUAL(1, gs->getPlayerCount());
        delete gs;
    }

    TEST(GetCurrentPlayerID_Correct) {
        GameState* gs = makeGameState();
        CHECK_EQUAL(10, gs->getCurrentPlayerID());
        delete gs;
    }

    TEST(NextTurn_ChangementJoueurCourant) {
        GameState* gs = makeGameState();
        int avant = gs->getCurrentPlayerID();
        gs->nextTurn();
        int apres = gs->getCurrentPlayerID();
        CHECK(avant != apres);
        delete gs;
    }

    TEST(NextTurn_RepasseSurPremierJoueur) {
        GameState* gs = makeGameState();
        gs->nextTurn();
        gs->nextTurn();
        CHECK_EQUAL(10, gs->getCurrentPlayerID());
        delete gs;
    }

    TEST(NextTurn_ResetHasRolledDice) {
        GameState* gs = makeGameState();
        gs->getPlayer(10).setHasRolledDice(true);
        gs->nextTurn();
        CHECK_EQUAL(false, gs->getPlayer(20).getHasRolledDice());
        delete gs;
    }

    TEST(TurnPhase_InitialTURN_START) {
        GameState* gs = new GameState();
        CHECK_EQUAL((int)GameState::TurnPhase::TURN_START, (int)gs->getTurnPhase());
        delete gs;
    }

    TEST(SetTurnPhase_BEFORE_ROLL) {
        GameState* gs = makeGameState();
        gs->setTurnPhase(GameState::TurnPhase::BEFORE_ROLL);
        CHECK_EQUAL((int)GameState::TurnPhase::BEFORE_ROLL, (int)gs->getTurnPhase());
        delete gs;
    }

    TEST(SetTurnPhase_WAITING_NEXT_TURN_READY) {
        GameState* gs = makeGameState();
        gs->setTurnPhase(GameState::TurnPhase::WAITING_NEXT_TURN_READY);
        CHECK_EQUAL((int)GameState::TurnPhase::WAITING_NEXT_TURN_READY, (int)gs->getTurnPhase());
        delete gs;
    }

    TEST(SetTurnPhase_BUILD_CHOICE) {
        GameState* gs = makeGameState();
        gs->setTurnPhase(GameState::TurnPhase::BUILD_CHOICE);
        CHECK_EQUAL((int)GameState::TurnPhase::BUILD_CHOICE, (int)gs->getTurnPhase());
        delete gs;
    }

    TEST(SetTurnPhase_PROPERTY_CHOICE) {
        GameState* gs = makeGameState();
        gs->setTurnPhase(GameState::TurnPhase::PROPERTY_CHOICE);
        CHECK_EQUAL((int)GameState::TurnPhase::PROPERTY_CHOICE, (int)gs->getTurnPhase());
        delete gs;
    }

    TEST(Board_40Cases) {
        GameState* gs = new GameState();
        CHECK_EQUAL(40, (int)gs->getBoard().size());
        delete gs;
    }

    TEST(LastDiceRoll_SetGet) {
        GameState* gs = makeGameState();
        gs->setLastDiceRoll(7);
        CHECK_EQUAL(7, gs->getLastDiceRoll());
        delete gs;
    }

    TEST(LastDiceRoll_InitialZero) {
        GameState* gs = new GameState();
        CHECK_EQUAL(0, gs->getLastDiceRoll());
        delete gs;
    }
}
