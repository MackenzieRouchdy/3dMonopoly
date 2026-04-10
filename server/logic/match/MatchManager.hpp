#pragma once

#include <unordered_map>
#include "Match.hpp"

class MatchManager {
private:
    static MatchManager instance;

    std::unordered_map<int, Match*> matches;
    int nextMatchId;

    std::unordered_map<int, Match*> clientToMatch;

    MatchManager();
    ~MatchManager();

    MatchManager(const MatchManager&) = delete;
    MatchManager& operator=(const MatchManager&) = delete;

public:
    static MatchManager* getInstance();

    int createMatch(int ownerID, int mapID, int numberTurn, int moneyStart);
    Match* getMatchByMatchID(int matchId);
    Match* getMatchByClientID(int matchId);
    void addClientToMatch(int clientID, int matchID);
    void removeClient(int clientID);
    void deleteMatch(int matchId);
};
