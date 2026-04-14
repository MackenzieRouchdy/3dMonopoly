#include "CmdUseCard.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

namespace Monopoly::Game {

    void CmdUseCard::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        try {
            // Get the card ID from the message
            int cardID = msg.data.at("cardID");

            // Validate turn
            if (match->getCurrentPlayerID() != msg.clientID) {
                throw std::runtime_error("NOT_YOUR_TURN");
            }

            // Apply the card's specific effect using the router
            routeCardEffect(match, msg.clientID, cardID);

            // Broadcast message (Server Push)
            json payload = {
                {"clientID", msg.clientID},
                {"cardID", cardID},
                {"newBalance", match->getPlayerMoney(msg.clientID)},
                {"newPosition", match->getPlayerPosition(msg.clientID)},
                {"inJail", match->isPlayerInJail(msg.clientID)}
            };
            json responseServerPush = MessageBuilder::buildServerPush(Codes::EventType::USE_CARD, payload);

            // Broadcast to everyone
            std::vector<int> allPlayers = match->getAllClientID();
            for (IObserver* o : obs) {
                o->update(responseServerPush, allPlayers);
            }

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION USE CARD: " << e.what() << std::endl;

            // Error
            json errorResponse = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::CANNOT_USE_CARD);
            std::vector<int> asker = {msg.clientID};
            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }
    
    void CmdUseCard::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdUseCard cmd;
        cmd.execute(match, msg, obs);
    }

    void CmdUseCard::routeCardEffect(Match* match, int clientID, int cardID) {
        switch (cardID) {
            // CHANCE CARDS
            case 100: effectMoveToStart(match, clientID); break;
            case 101: effectReceiveMoney(match, clientID, 200); break;
            case 102: effectPayMoney(match, clientID, 150); break;
            case 103: effectGetOutJailFree(match, clientID, cardID); break;
            case 104: effectGoToJail(match, clientID); break;

            // COMMUNITY CHEST CARDS
            case 200: effectReceiveMoney(match, clientID, 100); break;
            case 201: effectReceiveMoney(match, clientID, 100); break;
            case 202: effectPayMoney(match, clientID, 50); break;
            case 203: effectGetOutJailFree(match, clientID, cardID); break;
            case 204: effectPayMoney(match, clientID, 15); break;

            default:
                throw std::runtime_error("UNKNOWN_CARD_ID");
        }
    }

    void CmdUseCard::effectMoveToStart(Match* match, int clientID) {
        match->setPlayerPosition(clientID, 0);
        match->addPlayerMoney(clientID, 200);
    }

    void CmdUseCard::effectReceiveMoney(Match* match, int clientID, int amount) {
        match->addPlayerMoney(clientID, amount);
    }

    void CmdUseCard::effectPayMoney(Match* match, int clientID, int amount) {
        if (match->getPlayerMoney(clientID) < amount) {
            match->removePlayerMoney(clientID, match->getPlayerMoney(clientID));
        } else {
            match->removePlayerMoney(clientID, amount);
        }
    }

    void CmdUseCard::effectGetOutJailFree(Match* match, int clientID, int cardID) {
        match->giveGetOutOfJailCard(clientID, cardID);
    }

    void CmdUseCard::effectGoToJail(Match* match, int clientID) {
        match->sendPlayerToJail(clientID);
        match->setRolledDice(clientID, true);
    }
}
