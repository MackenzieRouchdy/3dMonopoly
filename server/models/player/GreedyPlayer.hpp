#pragma once

#include "IPlayer.hpp"
#include "Code.hpp"

class GreedyPlayer : public IPlayer {
public:
    GreedyPlayer(int id, const std::string& name) : IPlayer(id, name) {
        playerClass = Codes::PlayerClass::GREEDY;
    }
    GreedyPlayer(int id) : IPlayer(id) {
        playerClass = Codes::PlayerClass::GREEDY;
    }

    void onPassStart() override {
        // Earn 300 instead of 200 when passing start
        addMoney(300);
    }
};
