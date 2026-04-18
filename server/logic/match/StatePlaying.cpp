#include "StatePlaying.hpp"
#include "Match.hpp"
#include "GameState.hpp"

Codes::ErrorCode StatePlaying::errorForGameCommand(int subID) {
    switch (subID) {
        case Codes::SubID::Game::DICE_ROLLED:
            return Codes::ErrorCode::CANNOT_ROLL_DICE;
        case Codes::SubID::Game::GOT_OUT_OF_JAIL:
            return Codes::ErrorCode::CANNOT_GET_OUT_JAIL;
        case Codes::SubID::Game::USE_CARD:
            return Codes::ErrorCode::CANNOT_USE_CARD;
        case Codes::SubID::Game::PROPERTY_BOUGHT:
            return Codes::ErrorCode::CANNOT_BUY_PROPERTY;
        case Codes::SubID::Game::HOUSE_BUILT:
            return Codes::ErrorCode::CANNOT_BUY_HOUSE;
        case Codes::SubID::Game::END_TURN:
            return Codes::ErrorCode::CANNOT_END_TURN;
        case Codes::SubID::Game::READY_NEXT_TURN:
            return Codes::ErrorCode::CANNOT_READY_NEXT_TURN;
        default:
            return Codes::ErrorCode::UNKNOWN_ERROR;
    }
}

returnExecute StatePlaying::canExecuteJailChoice(int subID) {
    switch (subID) {
        case Codes::SubID::Game::GOT_OUT_OF_JAIL:
        case Codes::SubID::Game::USE_CARD:
            return returnExecute::success();
        default:
            return returnExecute::failure(errorForGameCommand(subID));
    }
}

returnExecute StatePlaying::canExecuteBeforeRoll(int subID) {
    switch (subID) {
        case Codes::SubID::Game::DICE_ROLLED:
        case Codes::SubID::Game::USE_CARD:
            return returnExecute::success();
        default:
            return returnExecute::failure(errorForGameCommand(subID));
    }
}

returnExecute StatePlaying::canExecuteAfterRoll(int subID) {
    switch (subID) {
        case Codes::SubID::Game::PROPERTY_BOUGHT:
        case Codes::SubID::Game::HOUSE_BUILT:
        case Codes::SubID::Game::USE_CARD:
        case Codes::SubID::Game::END_TURN:
            return returnExecute::success();
        default:
            return returnExecute::failure(errorForGameCommand(subID));
    }
}

returnExecute StatePlaying::canExecute(const Match& match, int clientID, int mainID, int subID) {
    if (mainID != Codes::MainID::GAME) {
        return returnExecute::failure(Codes::ErrorCode::UNKNOWN_ERROR);
    }

    auto phase = match.getGameState().getTurnPhase();

    if (subID == Codes::SubID::Game::READY_NEXT_TURN) {
        if (phase == GameState::TurnPhase::WAITING_NEXT_TURN) {
            return returnExecute::success();
        }
        return returnExecute::failure(Codes::ErrorCode::CANNOT_READY_NEXT_TURN);
    }

    if (match.getCurrentPlayerID() != clientID) {
        return returnExecute::failure(errorForGameCommand(subID));
    }

    switch (phase) {
        case GameState::TurnPhase::JAIL_CHOICE:
            return canExecuteJailChoice(subID);

        case GameState::TurnPhase::BEFORE_ROLL:
            return canExecuteBeforeRoll(subID);

        case GameState::TurnPhase::AFTER_ROLL:
            return canExecuteAfterRoll(subID);

        case GameState::TurnPhase::WAITING_NEXT_TURN:
            return returnExecute::failure(errorForGameCommand(subID));

        case GameState::TurnPhase::TURN_START:
            
            return returnExecute::failure(errorForGameCommand(subID));

        default:
            return returnExecute::failure(Codes::ErrorCode::UNKNOWN_ERROR);
    }
}