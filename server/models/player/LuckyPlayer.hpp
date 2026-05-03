#pragma once

#include "IPlayer.hpp"
#include "Code.hpp"

class LuckyPlayer : public IPlayer {
public:
    LuckyPlayer(int id, const std::string& name) : IPlayer(id, name) {
        playerClass = Codes::PlayerClass::LUCKY;
    }
    LuckyPlayer(int id) : IPlayer(id) {
        playerClass = Codes::PlayerClass::LUCKY;
    }

    void onRollDouble() override {
        // Earn 100 money on double
        addMoney(100);
    }
};
