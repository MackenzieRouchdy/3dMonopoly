#include <UnitTest++/UnitTest++.h>

#include "Code.hpp"
#include "GameState.hpp"
#include "IPlayer.hpp"

SUITE(GameStateUnitTests) {

    TEST(Test_GameState_Can_Add_Player) {
        GameState state;

        state.addPlayer(1, "unit_player", 1500, Codes::PlayerClass::GREEDY);

        CHECK_EQUAL(1, state.getPlayerCount());
        CHECK_EQUAL(1, state.getPlayer(1).getId());
        CHECK_EQUAL(1500, state.getPlayer(1).getMoney());
        CHECK_EQUAL(Codes::PlayerClass::GREEDY, state.getPlayer(1).getPlayerClass());
    }

    TEST(Test_GameState_Can_Set_Current_Player) {
        GameState state;

        state.addPlayer(1, "unit_player", 1500, Codes::PlayerClass::STANDARD);
        state.setCurrentPlayerID(1);

        CHECK_EQUAL(1, state.getCurrentPlayerID());
    }

    TEST(Test_GameState_Can_Change_Turn_Phase) {
        GameState state;

        state.setTurnPhase(GameState::TurnPhase::BEFORE_ROLL);
        CHECK(state.getTurnPhase() == GameState::TurnPhase::BEFORE_ROLL);

        state.setTurnPhase(GameState::TurnPhase::JAIL_CHOICE);
        CHECK(state.getTurnPhase() == GameState::TurnPhase::JAIL_CHOICE);

        state.setTurnPhase(GameState::TurnPhase::BUILD_CHOICE);
        CHECK(state.getTurnPhase() == GameState::TurnPhase::BUILD_CHOICE);
    }

    TEST(Test_GameState_Board_Exists) {
        GameState state;

        CHECK(state.getBoard().size() > 0);
    }
}
