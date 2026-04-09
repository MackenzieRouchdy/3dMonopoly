#pragma once

#include "json.hpp"
#include "Tile.hpp"
#include "ColorGroup.hpp"
#include <vector>
#include <string>

class Player;
class Property;

using json = nlohmann::json;

class GameState {
private:
    std::vector<Player> players; 
    std::vector<Tile> board;
    std::vector<int> cards;

    void incrementPlayerTurn();

    std::vector<Property*> getPropertiesByColor(ColorGroup color);

    int currentPlayerID = -1;

public:
    
    GameState() = default;
    ~GameState() = default;

    int getCurrentPlayerID();

    Player& getPlayer(int id);
    Property& getPropertyByIndex(int index);
    Property& getPropertyByID(int propertyID);
    Tile& getTile(int index);

    bool ownerHasAllPropertyColors(int playerId,  ColorGroup color);

    void addPlayer(int clientID);
    void addPlayer(int clientID, std::string name);
    void removePlayer(int clientID);
    
    int getPlayerCount() const;
    void nextTurn();

    std::vector<Player>& getPlayers();
    std::vector<Tile>& getBoard();
    std::vector<int>& getCards();
    std::vector<Property*> getAllProperties();

    json toJSON() const;
};
