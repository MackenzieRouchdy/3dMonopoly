#pragma once

#include "Property.hpp"
#include <string>
#include <vector>

//using json = nlohmann::json;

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

    Player(int id, const std::string& name)  : id(id), playerName(name) {}
    Player(int id)  : id(id) {}

    void move(int cases);
    void addMoney(int amount);
    void removeMoney(int amount);
    void setIsReady();
    bool checkIsReady();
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
    int getMoney();

    Property& getProperty(Properties property);


    

    //json toJSON() const;
};
