#pragma once

#include "Tile.hpp"
#include <string>

class GameState;

class OwnableTile : public Tile {
public: 
    int ownerID;
    std::string color;
    virtual int getCurrentRent(GameState& game) = 0;
};
