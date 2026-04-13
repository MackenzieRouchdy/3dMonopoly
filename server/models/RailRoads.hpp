#pragma once

#include "OwnableTile.hpp"
#include "GameState.hpp"

class RailRoads : public OwnableTile { 
private:
    int rent;
public:
    int getRent();
    int getCurrentRent(GameState& game);
};

