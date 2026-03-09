#include <UnitTest++.h>
#include "../../models/GameState.hpp"

TEST (GameState_Initialization) {
    GameState state;

    state.addPlayer(10);
    state.addPlayer(20);
    
    CHECK_EQUAL(2, state.getPlayerCount());
    
    CHECK_EQUAL(10, state.getCurrentPlayerID());
}


TEST (GameState_TurnManagement) {
    GameState state;
    state.addPlayer(1);
    state.addPlayer(2);
    state.addPlayer(3);

    CHECK_EQUAL(1, state.getCurrentPlayerID());
    
    state.nextTurn();
    CHECK_EQUAL(2, state.getCurrentPlayerID());

    state.nextTurn();
    CHECK_EQUAL(3, state.getCurrentPlayerID());
    
    state.nextTurn();
    CHECK_EQUAL(1, state.getCurrentPlayerID());
}

TEST (GameState_BoardInitialization) {
    GameState state;
    
    Property& p0 = state.getProperty(0);
    CHECK_EQUAL(0, p0.index);
    CHECK_EQUAL(-1, p0.ownerId);

    Property& p39 = state.getProperty(39);
    CHECK_EQUAL(39, p39.index);
}

TEST (GameState_PlayerAccess) {
    GameState state;
    state.addPlayer(42);
    
    Player& p = state.getPlayer(42);
    
    CHECK_EQUAL(0, p.position);
    p.move(5);

    CHECK_EQUAL(5, state.getPlayer(42).position);
}
