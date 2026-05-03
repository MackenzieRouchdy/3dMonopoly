#pragma once

#include <string>
#include <vector>
#include "Code.hpp"

class IPlayer {
protected:
    bool isReady = false;
    int id = -1;
    int money = 1500;
    int position = 0;
    bool inJail = false;
    int jailTime = 0;
    bool isEliminated = false;
    bool hasRolledDice = false;
    int doubleCount = 0;

public:
    std::string playerName;
    std::string token;
    Codes::PlayerClass playerClass = Codes::PlayerClass::STANDARD;
    std::vector<int> cards;

    IPlayer(int id, const std::string& name) : id(id), playerName(name) {}
    IPlayer(int id) : id(id) {}
    virtual ~IPlayer() = default;

    virtual int getId() const { return id; }
    virtual std::string getName() const { return playerName; }
    virtual std::string getToken() const { return token; }
    virtual Codes::PlayerClass getPlayerClass() const { return playerClass; }

    virtual int getMoney() const;
    virtual void addMoney(int amount);
    virtual void removeMoney(int amount);
    virtual bool isBankrupt() const;
    virtual bool getIsEliminated() const;

    virtual int getPosition() const;
    virtual void setPosition(int pos);
    virtual void move(int cases);

    virtual bool checkIfInJail() const;
    virtual void placeInJail();
    virtual void freeFromJail();
    virtual int getJailTime() const;
    virtual void incrementTurnsInJail();

    virtual bool checkIsReady() const;
    virtual void setIsReady();
    virtual void setNotReady();

    virtual bool getHasRolledDice() const;
    virtual void setHasRolledDice(bool state);

    virtual int getDoubleCount() const;
    virtual void incrementDoubleCount();
    virtual void resetDoubleCount();

    virtual std::vector<int>& getCards() { return cards; }

    // Hooks
    virtual void onSameTileAs(IPlayer& other) {}
    virtual void onRollDouble() {}
    virtual void onPassStart() {
        addMoney(200);
    }
};
