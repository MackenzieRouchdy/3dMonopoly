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

    std::vector<IOwnableTile*> getPropertiesByColor(EColorGroup color);

    
    int lastDiceRoll = 0;  // somme du dernier lancer, utilisée par UtilityTile::getCurrentRent

public:
    enum class TurnPhase {
        TURN_START,
        JAIL_CHOICE,
        BEFORE_ROLL,
        AFTER_ROLL,
        WAITING_NEXT_TURN,
        PROPERTY_CHOICE,
        BUILD_CHOICE,
        WAITING_NEXT_TURN_READY, 
        CARD_CHOICE
    };

    int currentPlayerID = -1;
    TurnPhase getTurnPhase() const;
    void setTurnPhase(TurnPhase phase);

    TurnPhase turnPhase;

    GameState();
    ~GameState() = default;

    int getCurrentPlayerID() const;

    const Player& getPlayer(int id) const;
    Player& getPlayer(int id);
    IOwnableTile& getPropertyByIndex(int index);
    IOwnableTile& getPropertyByIndex(int index) const;
    IOwnableTile& getPropertyByID(int propertyID);
    ITile& getTile(int index);

    bool ownerHasAllPropertyColors(int playerId,  EColorGroup color);

    void addPlayer(int clientID, const std::string& name, int initialMoney);
    void removePlayer(int clientID);
    
    int getPlayerCount() const;
    void nextTurn();


    std::vector<Player>& getPlayers();
    const std::vector<Player>& getPlayers() const;
    std::vector<std::shared_ptr<ITile>>& getBoard();
    const std::vector<std::shared_ptr<ITile>>&  getBoard() const;
    const std::vector<int>& getCards() const;
    std::vector<IOwnableTile*> getAllProperties();

    json toJSON() const;

    void setLastDiceRoll(int roll);
    int  getLastDiceRoll() const;
};
