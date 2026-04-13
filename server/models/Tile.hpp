#pragma once

#include "TileType.hpp"
#include <string>

class Tile {
private:
public:
    std::string propertyName; 
    TileType type;

    virtual ~Tile() = default;
};
