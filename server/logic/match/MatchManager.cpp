#include "MatchManager.hpp"

MatchManager MatchManager::instance;

MatchManager::MatchManager() : nextMatchId(1) {}

MatchManager::~MatchManager() {
    for (auto& pair : matches)
        delete pair.second;
    matches.clear();
}

MatchManager* MatchManager::getInstance() {
    return &instance;
}

int MatchManager::createMatch() {
    int id = nextMatchId++;
    matches[id] = new Match(id);

    return id;
}

Match* MatchManager::getMatch(int matchId) {
    auto it = matches.find(matchId);
    if (it != matches.end()) {
        return it->second;
    }
    
    return nullptr; 
}

void MatchManager::removeMatch(int matchId) {
    auto it = matches.find(matchId);
    if (it != matches.end()) {
        delete it->second;
        matches.erase(it);
    }
}
