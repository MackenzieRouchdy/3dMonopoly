#pragma once

#include <vector>
#include "IObserver.hpp"
#include "IMatchState.hpp"
#include "GameState.hpp"

class Match {
private:
    int id;
    IMatchState* statesRules;
    GameState& gameState;
    std::vector<IObserver*> observers;

public:
    Match(int matchId);
    ~Match();

    bool joinMatch(int clientID);
    void addObserver(IObserver* obs);
    void notifyObservers();
    void setState(IMatchState* newState);
    GameState& getGameState();
};
