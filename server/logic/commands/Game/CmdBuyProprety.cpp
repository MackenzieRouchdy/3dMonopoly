#include "CmdBuyProprety.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include <iostream>

namespace Monopoly::Game {

    void CmdBuyProprety::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdBuyProprety] Client " << msg.clientID
                  << " buying property " << msg.data.at("propertyID")
                  << std::endl;

        try {
            int propertyID = msg.data.at("propertyID");
            int propertyPrice = match->getPropertyPrice(propertyID);

            /*
                On retire d'abord l'argent.
                Si le joueur n'a pas assez, IPlayer::removeMoney()
                le met en faillite.
            */
            match->removePlayerMoney(msg.clientID, propertyPrice);

            RefreshResult refresh = match->refreshMatchState();
            std::vector<int> eliminated = refresh.newlyEliminated;

            /*
                Si le joueur est devenu failli à cause de l'achat,
                on ne lui donne pas la propriété.
            */
            bool buyerBankrupt = match->getGameState()
                                      .getPlayer(msg.clientID)
                                      .isBankrupt();

            if (!buyerBankrupt) {
                match->setPropertyOwner(propertyID, msg.clientID);

                if (match->getPlayerHasRolledDouble(msg.clientID)) {
                    match->setTurnPhase(GameState::TurnPhase::PROPERTY_CHOICE);
                } else {
                    match->setTurnPhase(GameState::TurnPhase::WAITING_NEXT_TURN);
                }
            }

            std::vector<int> allPlayers = match->getActivePlayerIDs();

            /*
                Réponse directe au joueur qui achète.
                Les tests p1BuyProperty / p2BuyProperty attendent une réponse
                avec le même mainID/subID que la requête, donc subID == PROPERTY_BOUGHT.
            */
            json response = MessageBuilder::buildResponse(
                msg.mainID,
                msg.subID,
                {
                    {"clientID", msg.clientID},
                    {"propertyID", propertyID},
                    {"ownerID", buyerBankrupt ? -1 : msg.clientID},
                    {"newBalance", match->getPlayerMoney(msg.clientID)}
                }
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(response, asker);
            }

            json responseServerPush = MessageBuilder::buildServerPush(
                Codes::EventType::PROPERTY_BOUGHT,
                {
                    {"clientID", msg.clientID},
                    {"propertyID", propertyID},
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
