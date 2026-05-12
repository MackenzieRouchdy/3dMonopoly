#include "CmdBuyHouse.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {

    void CmdBuyHouse::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdBuyHouse] Client " << msg.clientID
                  << " buying " << msg.data.at("totalHouses")
                  << " houses for property " << msg.data.at("propertyID")
                  << std::endl;

        try {
            int propertyID = msg.data.at("propertyID");

            /*
                Dans les tests, totalHouses représente le nombre total voulu.
                Exemple :
                p1BuyHouse(39, 1) => on veut 1 maison au total
                p1BuyHouse(39, 2) => on veut 2 maisons au total
                p1BuyHouse(39, 3) => on veut 3 maisons au total

                Donc on calcule combien il faut réellement ajouter.
            */
            int desiredTotalHouses = msg.data.at("totalHouses");
            int currentHouseCount = match->getPropertyHouseCount(propertyID);
            int housesToAdd = desiredTotalHouses - currentHouseCount;

            if (housesToAdd < 0) {
                housesToAdd = 0;
            }

            int housePrice = match->getHousePrice(propertyID);

            match->removePlayerMoney(msg.clientID, housePrice * housesToAdd);
            match->addHouseToProperty(propertyID, housesToAdd);

            if (match->getPlayerHasRolledDouble(msg.clientID)) {
                match->setTurnPhase(GameState::TurnPhase::BEFORE_ROLL);
            } else {
                match->setTurnPhase(GameState::TurnPhase::WAITING_NEXT_TURN);
            }

            RefreshResult refresh = match->refreshMatchState();
            std::vector<int> eliminated = refresh.newlyEliminated;

            std::vector<int> allPlayers = match->getActivePlayerIDs();

            /*
                Réponse directe au joueur qui achète la maison.
                Les tests p1BuyHouse attendent une réponse avec subID == HOUSE_BUILT.
            */
            json response = MessageBuilder::buildResponse(
                msg.mainID,
                msg.subID,
                {
                    {"clientID", msg.clientID},
                    {"propertyID", propertyID},
                    {"totalHouses", match->getPropertyHouseCount(propertyID)},
                    {"housesAdded", housesToAdd},
                    {"newBalance", match->getPlayerMoney(msg.clientID)}
                }
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(response, asker);
            }

            json responseServerPush = MessageBuilder::buildServerPush(
                Codes::EventType::HOUSE_BUILT,
                {
                    {"clientID", msg.clientID},
                    {"propertyID", propertyID},
                    {"totalHouses", match->getPropertyHouseCount(propertyID)},
                    {"newBalance", match->getPlayerMoney(msg.clientID)}
                }
            );

            for (IObserver* o : obs) {
                o->update(responseServerPush, allPlayers);

                if (!eliminated.empty()) {
                    json elimMsg = MessageBuilder::buildServerPush(
                        Codes::EventType::PLAYER_ELIMINATED,
                        {
                            {"clientID", eliminated}
                        }
                    );

                    o->update(elimMsg, allPlayers);
                }

                if (refresh.turnChanged) {
                    json turnMsg = MessageBuilder::buildServerPush(
                        Codes::EventType::TURN_CHANGED,
                        {
                            {"currentClientID", match->getCurrentPlayerID()}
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

                json endMsg = MessageBuilder::buildServerPush(
                    Codes::EventType::GAME_ENDED,
                    endPayload
                );

                for (IObserver* o : obs) {
                    o->update(endMsg, allPlayers);
                }
            }

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION BUY HOUSE: " << e.what() << std::endl;

            json errorResponse = MessageBuilder::buildError(
                msg.mainID,
                msg.subID,
                Codes::ErrorCode::CANNOT_BUY_HOUSE
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }

    void CmdBuyHouse::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdBuyHouse cmd;
        cmd.execute(match, msg, obs);
    }

}
