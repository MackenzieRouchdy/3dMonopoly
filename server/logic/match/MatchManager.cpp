#include "MatchManager.hpp"

MatchManager MatchManager::instance;

MatchManager::MatchManager() : nextMatchId(1) {}

MatchManager::~MatchManager() {
    for (auto& pair : matches)
        delete pair.second;
    matches.clear();
    clientToMatch.clear();
}

MatchManager* MatchManager::getInstance() {
    return &instance;
}

int MatchManager::createMatch(int ownerID, std::string username, int mapID, int numberTurn, int moneyStart) {
    int id = nextMatchId++;
    matches[id] = new Match(id, ownerID, username, mapID, numberTurn, moneyStart);
    std::cout << "[MatchManager] Created Match " << id << " for owner " << ownerID << std::endl;
    return id;
}

Match* MatchManager::getMatchByMatchID(int matchId) {
    auto it = matches.find(matchId);
    if (it != matches.end()) {
        return it->second;
    }
    
    return nullptr; 
}

Match* MatchManager::getMatchByClientID(int clientID) {
    auto it = clientToMatch.find(clientID);

    if (it != clientToMatch.end()) {
        return it->second;
    }

    return nullptr; 
}

void MatchManager::addClientToMatch(int clientID, int matchID) {
    Match* m = getMatchByMatchID(matchID);
    if (m != nullptr) {
        clientToMatch[clientID] = m;
        std::cout << "[MatchManager] Mapped Client " << clientID << " to Match " << matchID << std::endl;
    }
}

void MatchManager::removeClient(int clientID) {
    std::cout << "[MatchManager] Removing Client " << clientID << " from mapping" << std::endl;
    clientToMatch.erase(clientID);
}

void MatchManager::deleteMatch(int matchId) {
    auto it = matches.find(matchId);
    if (it != matches.end()) {
        std::cout << "[MatchManager] Deleting Match " << matchId << std::endl;
        delete it->second;
        matches.erase(it);
    }
}
