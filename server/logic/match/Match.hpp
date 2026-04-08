#pragma once

#include <vector>
#include "IObserver.hpp"
#include "IMatchState.hpp"
#include "GameState.hpp"
#include "Code.hpp"
#include <iostream>
#include <string>
#include "json.hpp"

class Match {
private:
    int id;
    IMatchState* statesRules;
    GameState gameState;
    std::vector<IObserver*> observers;

public:
    Match(int matchId);
    ~Match();

    bool joinMatch(int clientID);
    void addObserver(IObserver* obs);
    void notifyObservers();
    void setState(IMatchState* newState);
    GameState& getGameState();


    // Lobby
    std::vector<int> getAllClientID();
    void removePlayerMoney(int clientID, int money);
    void setPlayerReadyForNextTurn(int clientID);
    bool areAllPlayersReady();
    int getOwnerID();
    void start();
    void addPlayer(int matchID, int clientID, std::string username);
    void removePlayer(int clientID);


    // Game
    void setPlayerReady(int clientID);
    int getCurrentPlayerID();
    bool hasRolledDice(int clientID);
    bool isPlayerInJail(int clientID);
    void releasePlayerFromJail(int clientID);
    void sendPlayerToJail(int clientID);
    int getDoubleCount(int clientID);
    void resetDoubleCount(int clientID);
    void addPlayerMoney(int clientID, int money);
    enum TILE getTileType(int clientID);
    int calculateRent(int position);
    int randomCard(enum TILE t);
    void setRolledDice(int clientID, bool state);
    void incrementTurnsInJail(int clientID);
    void nextTurn();
    bool isEveryoneReadyForNextTurn();
    int getPropertyOwner(int propertyID);
    int canBuyHouse(int propertyID);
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
};
