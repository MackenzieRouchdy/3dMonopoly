#pragma once

#include <unordered_map>
#include "Match.hpp"

class MatchManager {
private:
    static MatchManager instance;

    std::unordered_map<int, Match*> matches;
    int nextMatchId;

    MatchManager();
    ~MatchManager();

    MatchManager(const MatchManager&) = delete;
    MatchManager& operator=(const MatchManager&) = delete;

public:
    static MatchManager* getInstance();

    int createMatch();
    Match* getMatch(int matchId);
    void removeMatch(int matchId);
    Match* getMatchByClientID(int a);
    void addClientToMatch(int clientID, int matchID);
    void removeClient(int clientID);
};
