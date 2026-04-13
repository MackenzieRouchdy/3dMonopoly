#pragma once

#include "json.hpp"
#include "ITile.hpp"
#include "EColorGroup.hpp"
#include <vector>
#include <string>

class Player;
class IOwnableTile;

using json = nlohmann::json;

class GameState {
private:
    std::vector<Player> players; 
    std::vector<std::shared_ptr<ITile>> board;
    std::vector<int> cards;

    void incrementPlayerTurn();

    std::vector<IOwnableTile*> getPropertiesByColor(EColorGroup color);

    int currentPlayerID = -1;

public:
    
    GameState();
    ~GameState() = default;

    int getCurrentPlayerID();

    Player& getPlayer(int id);
    IOwnableTile& getPropertyByIndex(int index);
    IOwnableTile& getPropertyByID(int propertyID);
    ITile& getTile(int index);

    bool ownerHasAllPropertyColors(int playerId,  EColorGroup color);

    void addPlayer(int clientID, std::string name);
    void removePlayer(int clientID);
    
    int getPlayerCount() const;
    void nextTurn();

    std::vector<Player>& getPlayers();
    std::vector<std::shared_ptr<ITile>>& getBoard();
    std::vector<int>& getCards();
    std::vector<IOwnableTile*> getAllProperties();

    json toJSON() const;
};
