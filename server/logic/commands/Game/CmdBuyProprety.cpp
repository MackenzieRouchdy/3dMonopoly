#include "CmdBuyProprety.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {
    void CmdBuyProprety::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdBuyProprety] Client " << msg.clientID << " buying property " << msg.data.at("propertyID") << std::endl;
        try {
            int propertyID = msg.data.at("propertyID");
            int propertyPrice = match->getPropertyPrice(propertyID);

        match->removePlayerMoney(msg.clientID, propertyPrice);
        match->setPropertyOwner(propertyID, msg.clientID);

        if (match->getPlayerHasRolledDouble(msg.clientID)) {
            match->setTurnPhase(GameState::TurnPhase::PROPERTY_CHOICE);
        } else {
            match->setTurnPhase(GameState::TurnPhase::WAITING_NEXT_TURN);
        }
        
        RefreshResult refresh = match->refreshMatchState();
        std::vector<int> eliminated = refresh.newlyEliminated;

        std::vector<int> allPlayers = match->getActivePlayerIDs();

        json responseServerPush = MessageBuilder::buildServerPush(Codes::EventType::PROPERTY_BOUGHT, {
            {"clientID", msg.clientID},
            {"propertyID", propertyID},
            {"newBalance", match->getPlayerMoney(msg.clientID)}
        });

        for (IObserver* o : obs) {
            o->update(responseServerPush, allPlayers);

            if (!eliminated.empty()) {
                json elimMsg = MessageBuilder::buildServerPush(Codes::EventType::PLAYER_ELIMINATED, {{"clientID", eliminated}});
                o->update(elimMsg, allPlayers);
            }

            if (refresh.turnChanged) {
                match->nextTurn();
                match->beginTurn();
                json turnMsg = MessageBuilder::buildServerPush(Codes::EventType::TURN_CHANGED,
                    {
                        {"currentClientID", match->getCurrentPlayerID()},
                        {"nb_turn", match->getTurnNumber()}
                    }
                );
                o->update(turnMsg, allPlayers);
            }
        }

        if (match->isFinished()) {
            json leaderboard = match->getLeaderboard();
            json endPayload = {
                {"winnerID", leaderboard[0]["clientID"]},
                {"classement", leaderboard}
            };
            json endMsg = MessageBuilder::buildServerPush(Codes::EventType::GAME_ENDED, endPayload);
            for (IObserver* o : obs) {
                o->update(endMsg, allPlayers);
            }
        }

    } catch (const std::exception& e) {
        std::cout << "EXCEPTION BUY PROPERTY: " << e.what() << std::endl;

        json errorResponse = MessageBuilder::buildError(
            msg.mainID,
            msg.subID,
            Codes::ErrorCode::CANNOT_BUY_PROPERTY
        );
        std::vector<int> asker = {msg.clientID};

        for (IObserver* o : obs) {
            o->update(errorResponse, asker);
        }
    }
}

    void CmdBuyProprety::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdBuyProprety cmd;
        cmd.execute(match, msg, obs);
    }
}