#pragma once

#include "OwnableTile.hpp"
#include "GameState.hpp"

class Utilities : public OwnableTile { 
private:
    int rent;
public:
    int getRent();
    int getCurrentRent(GameState& game);
};