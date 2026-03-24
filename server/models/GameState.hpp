#pragma once

#include "json.hpp"
#include "Player.hpp"

using json = nlohmann::json;

class GameState {
private:

public:
    GameState() = default;
    ~GameState() = default;

    // Ajoute le joueur via son clientID
    void addPlayer(int clientID);

    json toJSON() const;
};
