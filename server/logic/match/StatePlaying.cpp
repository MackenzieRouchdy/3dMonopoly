#include "StatePlaying.hpp"
#include "Match.hpp"
#include "Message.hpp"
#include "Code.hpp"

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

returnExecute StatePlaying::canExecute(const Match& match, const Message& msg) {
    if (msg.mainID != Codes::MainID::GAME) {
        return returnExecute::failure(Codes::ErrorCode::UNKNOWN_ERROR);
    }

    switch (msg.subID) {
        case Codes::SubID::Game::DICE_ROLLED:
            return match.canRollDice(msg.clientID);

        case Codes::SubID::Game::GOT_OUT_OF_JAIL:
            return match.canGetOutJail(msg.clientID, msg.data);

        case Codes::SubID::Game::USE_CARD: {
            if (!msg.data.contains("cardID") || !msg.data["cardID"].is_number_integer()) {
                return returnExecute::failure(Codes::ErrorCode::CANNOT_USE_CARD);
            }

            int cardID = msg.data["cardID"];
            return match.canUseCard(msg.clientID, cardID, msg.data);
        }

        case Codes::SubID::Game::PROPERTY_BOUGHT: {
            if (!msg.data.contains("propertyID") || !msg.data["propertyID"].is_number_integer()) {
                return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
            }

            int propertyID = msg.data["propertyID"];
            return match.canBuyProperty(msg.clientID, propertyID);
        }

        case Codes::SubID::Game::HOUSE_BUILT: {
            if (!msg.data.contains("propertyID") || !msg.data["propertyID"].is_number_integer()) {
                return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
            }

            int propertyID = msg.data["propertyID"];
            return match.canBuildHouse(msg.clientID, propertyID);
        }

        case Codes::SubID::Game::END_TURN:
            return match.canEndTurn(msg.clientID);

        case Codes::SubID::Game::READY_NEXT_TURN:
            return match.canReadyNextTurn(msg.clientID);

        default:
            return returnExecute::failure(Codes::ErrorCode::UNKNOWN_ERROR);
    }
}
