#pragma once

#include "GameState.hpp"
#include "IMatchState.hpp"
#include "IObserver.hpp"
#include "EColorGroup.hpp"
#include "json.hpp"
#include <memory>
#include <vector>
#include <string>
#include <StateFinished.hpp>
using json = nlohmann::json;

class Match {
private:
    int id;
    std::unique_ptr<IMatchState> state;
    GameState gameState;
    std::vector<IObserver*> observers;
    int clientOwnerId; 
    int mapID;
    int numberTurn;
    int moneyStart;

    IOwnableTile& getProperty(int propertyID);
    const IOwnableTile& getProperty(int propertyID) const ;

public:
    Match(int matchId, int ownerId, std::string username, int mapID, int numberTurn, int moneyStart);
    Match(int matchId);
    ~Match();
    void setState(std::unique_ptr<IMatchState> newState);
    IMatchState& getState() const;
    const GameState& getGameState() const;

#ifdef TEST_MODE
    static void setForcedCard(int cardID) {
        forcedCardID    = cardID;
        hasForcedCard   = true;
    }
    static void clearForcedCard() {
        hasForcedCard = false;
    }
private:
    static int  forcedCardID;
    static bool hasForcedCard;
public:
#endif


    // Lobby
    void removePlayer(int clientID);
    std::vector<int> getAllClientID();
    void removePlayerMoney(int clientID, int money);
    void setPlayerReadyForNextTurn(int clientID);
    bool areAllPlayersReady();
    int getOwnerID();
    void start();
    bool addPlayer(int clientID, std::string username);


    // Game
    void setPlayerReady(int clientID);
    int getCurrentPlayerID() const;
    bool hasRolledDice(int clientID) const;
    bool isPlayerInJail(int clientID) const;
    void releasePlayerFromJail(int clientID);
    void sendPlayerToJail(int clientID);
    int getDoubleCount(int clientID);
    void resetDoubleCount(int clientID);
    void addPlayerMoney(int clientID, int money);
    enum ETileType getETileType(int clientID);
    int calculateRent(int position);
    int randomCard(enum ETileType t);
    void setRolledDice(int clientID, bool state);
    void incrementTurnsInJail(int clientID);
    void nextTurn();
    bool isEveryoneReadyForNextTurn();
    int getPropertyOwner(int propertyID);
    int getHousePrice(int propertyID);
    void addHouseToProperty(int propertyID);
    int getPropertyPrice(int propertyID);
    void setPropertyOwner(int prepertyID, int clientID);
    int getPlayerMoney(int clientID) const;
    void resetAllPlayersReady();   
    
    void giveGetOutOfJailCard(int clientID, int cardID);
    void setPlayerPosition(int clientID, int position);
    int getPropertyHouseCount(int clientID);
    int getTurnsInJail(int clientID) const;
    void incrementDoubleCount(int clientID);
    int getPlayerPosition(int clientID) const;
    int getMapID();
    int getNumberTurn();
    int getMoneyStart();
    json getPlayersJSON();
    void setLastDiceRoll(int roll);
    GameState& getGameState();
    void removePlayerCard(int playerId, int cardId);

    //validation
    returnExecute canRollDice(int playerId) const;
    returnExecute canBuyProperty(int playerId, int propertyId) const;
    returnExecute canBuildHouse(int playerId, int propertyId) const;
    returnExecute canUseCard(int playerId, int cardId, const nlohmann::json& data) const;
    returnExecute canGetOutJail(int playerId, const nlohmann::json& data) const;
    returnExecute canEndTurn(int playerId) const;
    returnExecute canReadyNextTurn(int playerId) const;
    returnExecute canExecute(int playerId, int mainID, int subID, const nlohmann::json& data) const;

    //validation helper
    bool hasPlayer(int playerId) const;
    bool isCurrentPlayer(int playerId) const;
    bool isPlayerActive(int playerId) const;
    bool isPlaying() const;
    bool hasPendingResolution() const;
    bool isValidPropertyId(int propertyId) const;
    bool isBuildableProperty(int propertyId) const;
    bool playerOwnsProperty(int playerId, int propertyId) const;
    bool playerOwnsFullColorGroup(int playerId, int propertyId) const;
    bool canPlayerAfford(int playerId, int amount) const;
    bool playerHasCard(int playerId, int cardId) const;
    bool canPlayerAttemptJailRoll(int playerId) const;
    bool respectsEvenBuildingRule(int propertyId) const;
    bool isPlayerOnProperty(int playerId, int propertyId) const;
    bool isValidCardId(int cardId) const;

    //lobby
    returnExecute canJoinLobby(int playerId, const json& data) const;
    returnExecute canLeaveLobby(int playerId) const;
    returnExecute canReadyLobby(int playerId) const;
    returnExecute canStartGame(int playerId) const;

    //lobby helpers
    bool isWaiting() const;
    bool playerIsInLobby(int playerId) const;
    bool isOwner(int playerId) const;
    bool isLobbyFull() const;
    bool hasMinimumPlayersToStart() const;
    bool allPlayersReadyToStart() const;
    void setOwner(int playerId);
    bool transferOwnerIfNeeded(int leavingPlayerId);

    //playing phases
    void beginTurn();
    void setTurnPhase(GameState::TurnPhase phase);
    void refreshMatchState();
    bool isGameFinishedCondition() const;
    

};
