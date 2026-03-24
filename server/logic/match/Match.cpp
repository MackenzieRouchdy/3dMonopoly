#include "Match.hpp"

Match::Match(int matchId) : id(matchId), statesRules(nullptr) {}

Match::~Match() {
    delete statesRules;
}

bool Match::joinMatch(int clientID) {
    gameState.addPlayer(clientID);
    return true;
}

void Match::addObserver(IObserver* obs) {
    observers.push_back(obs);
}

void Match::notifyObservers() {
    json data = gameState.toJSON();
    std::vector<int> recipients; 
    
    for (IObserver* obs : observers) {
        obs->update(data, recipients);
    }
}

void Match::setState(IMatchState* newState) {
    delete statesRules;
    statesRules = newState;
}

GameState& Match::getGameState() {
    return gameState;
}
