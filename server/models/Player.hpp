#pragma once

#include <string>
#include <vector>

class Player {
private:
    bool isReady    = false;
    int  id         = -1;
    int  money      = 0;
    int  position   = 0;
    bool inJail     = false;
    int  jailTime   = 0;
    bool isEliminated  = false;
    bool hasRolledDice = false;
    int  doubleCount   = 0;
    //connection variables
    int clientID;
    int userID = -1; // used for reconnection
    bool connected = true;

public:
    std::string playerName;
    std::string token;
    std::string playerClass;
    
    std::vector<int> cards;

    Player(int id, const std::string& name) : id(id), clientID(id), playerName(name) {}
    Player(int id) : id(id), clientID(id) {}

    void move(int cases);
    void addMoney(int amount);
    void removeMoney(int amount);
    void setIsReady();
    bool checkIsReady()const;
    void setNotReady();
    void setHasRolledDice(bool state);
    bool getHasRolledDice() const;
    int getId() const;
    void placeInJail();
    void freeFromJail();
    bool checkIfInJail() const;
    void incrementTurnsInJail();
    void incrementDoubleCount();
    int getDoubleCount() const;
    void resetDoubleCount();
    bool getIsEliminated() const;
    int getMoney() const;
    bool isBankrupt() const;

    // ─── Nouveaux getters/setters ─────────────────────────────────────
    int getPosition() const;      // retourne la position sur le plateau (0-39)
    void setPosition(int pos);    // place le joueur à une position précise
    int getJailTime() const;      // retourne le nombre de tours en prison
    void setConnected(bool v);
    bool isConnected() const;

    int getUserID() const;
    void setUserID(int userID);
    int getClientID() const;
    void setClientID(int clientID);
};
