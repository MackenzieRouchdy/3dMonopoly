#pragma once

#include "GameState.hpp"
#include "IMatchState.hpp"
#include "IObserver.hpp"
#include "json.hpp"
#include <memory>
#include <vector>
#include <string>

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

public:
    Match(int matchId, int ownerId, std::string username, int mapID, int numberTurn, int moneyStart);
    Match(int matchId);
    ~Match();
    void setState(std::unique_ptr<IMatchState> newState);
    IMatchState& getState() const;
    const GameState& getGameState() const;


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
    bool hasRolledDice(int clientID);
    bool isPlayerInJail(int clientID);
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
    bool canBuyHouse(int propertyID);
    int getHousePrice(int propertyID);
    void addHouseToProperty(int propertyID);
    int getPropertyPrice(int propertyID);
    void setPropertyOwner(int prepertyID, int clientID);
    int getPlayerMoney(int clientID);
    
    void giveGetOutOfJailCard(int clientID, int cardID);
    void setPlayerPosition(int clientID, int position);
    int getPropertyHouseCount(int clientID);
    int getTurnsInJail(int clientID);
    void incrementDoubleCount(int clientID);
    int getPlayerPosition(int clientID);
    int getMapID();
    int getNumberTurn();
    int getMoneyStart();
    json getPlayersJSON();
    void setLastDiceRoll(int roll);
};
