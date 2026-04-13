#pragma once

#include "StreetTile.hpp"
#include "EProperties.hpp"
#include <string>
#include <vector>

class Player {
private:
    bool isReady;

    int id;
    int money;
    int position;
    bool inJail;
    int jailTime;
    bool isEliminated = false;
    bool hasRolledDice = false;
    int doubleCount;

public:
    std::string playerName;
    std::string token;
    std::string playerClass;
    
    std::vector<int> cards;

    Player(int id, const std::string& name) : id(id), playerName(name) {}
    Player(int id) : id(id) {}

    void move(int cases);
    void addMoney(int amount);
    void removeMoney(int amount);
    void setIsReady();
    bool checkIsReady()const;
    void setNotReady();
    void setHasRolledDice(bool state);
    bool getHasRolledDice();
    int getId() const;
    void placeInJail();
    void freeFromJail();
    bool checkIfInJail() const;
    void incrementTurnsInJail();
    void incrementDoubleCount();
    int getDoubleCount();
    void resetDoubleCount();
    bool getIsEliminated();
    int getMoney() const;

    // ─── Nouveaux getters/setters ─────────────────────────────────────
    int getPosition() const;      // retourne la position sur le plateau (0-39)
    void setPosition(int pos);    // place le joueur à une position précise
    int getJailTime() const;      // retourne le nombre de tours en prison

    StreetTile& getProperty(EProperties property);
};
