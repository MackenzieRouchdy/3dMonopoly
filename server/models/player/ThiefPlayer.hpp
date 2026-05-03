#pragma once

#include "IPlayer.hpp"
#include "Code.hpp"

class ThiefPlayer : public IPlayer {
public:
    ThiefPlayer(int id, const std::string& name) : IPlayer(id, name) {
        playerClass = Codes::PlayerClass::THIEF;
    }
    ThiefPlayer(int id) : IPlayer(id) {
        playerClass = Codes::PlayerClass::THIEF;
    }

    void onSameTileAs(IPlayer& other) override {
        // Steal 50 money from other player
        int amountToSteal = 50;
        if (other.getMoney() < amountToSteal) {
            amountToSteal = other.getMoney();
        }
        other.removeMoney(amountToSteal);
        addMoney(amountToSteal);
    }
};
