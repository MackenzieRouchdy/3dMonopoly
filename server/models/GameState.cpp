#include "GameState.hpp"
#include "Player.hpp"
#include "Properties.hpp"
#include "Property.hpp"

Player& GameState::getPlayer(int clientID)  {
    int size = getPlayerCount();
    if (size != 0) { 
        for (int i = 0; i < size; i++) {
            Player& p = players.at(i);
            if (clientID == p.getId()) {
                return p;
            }
        }
    }
    throw std::runtime_error("Joueur pas trouvé");
}

Property& GameState::getPropertyByIndex(int index) {
    Tile& t = board.at(index);

    if (auto p = dynamic_cast<Property*>(&t)) {
        return *p;
    }
    throw std::runtime_error("Tile is not a property");
}

Property& GameState::getPropertyByID(int propertyID) {

    int size = getAllProperties().size();

    for (int i = 0; i < size; i++) {
        Property& p = *getAllProperties().at(i);
        if (p.getPropertyID() == propertyID) {
            return p;
        }
    }

    throw std::runtime_error("No Property");
}

Tile& GameState::getTile(int index) {
    return board.at(index);
}

void GameState::addPlayer(int clientID, std::string name) {
    Player p(clientID, name);
    players.emplace_back(p);
}

int GameState::getPlayerCount() const {
    return players.size();
}

void GameState::nextTurn() {
    int size = getPlayerCount();

    if (size == 0) {
        throw std::runtime_error("Aucun joueur");
    }

    if (currentPlayerID == -1) {
        int r = rand() % size;
        currentPlayerID = players.at(r).getId();
        return;
    }


    int currentPlayerIndex = -1;
    for (int i = 0; i < size; i++) {
        if (players.at(i).getId() == currentPlayerID) {
            currentPlayerIndex = i;
            break;
        }
    }

    if (currentPlayerIndex == -1) {
        throw std::runtime_error("Joueur courant introuvable");
    }

    for (int i = 1; i <= size; i++) {
        int nextIndex = (currentPlayerIndex + i) % size;
        if (!players.at(nextIndex).getIsEliminated()) {
            currentPlayerID = players.at(nextIndex).getId();
            return;
        }
    }

    throw std::runtime_error("Aucun joueur actif");
}

std::vector<Property*> GameState::getPropertiesByColor(ColorGroup color) {
    std::vector<Property*> result;

    for (auto& t : board) {
        if (auto p = dynamic_cast<Property*>(&t)) {
            if (p->getColor() == color) {
                result.push_back(p);
            }
        }
    }

    return result;
}

bool GameState::ownerHasAllPropertyColors(int ownerId, ColorGroup color)  {
    std::vector<Property*> neededProperties = getPropertiesByColor(color);

    if (neededProperties.empty()) {
        return false;
    }

    for (int i = 0; i < neededProperties.size(); i++) {
        if(neededProperties.at(i)->getOwnerId() != ownerId) {
            return false;
        }
    }
    return true;
 }

 std::vector<Player>& GameState::getPlayers() {
    return players;
 }

std::vector<Tile>& GameState::getBoard() {
    return this->board;
}

 int GameState::getCurrentPlayerID() {
     return this->currentPlayerID;
 }

 std::vector<int>& GameState::getCards() {
    return this->cards;
 }

 std::vector<Property*> GameState::getAllProperties() {
    std::vector<Property*> result;
    
    for (auto& t : board) {
        if (auto p = dynamic_cast<Property*>(&t)) {
            result.emplace_back(p);
        }
    }
    return result;
 }

void GameState::removePlayer(int clientID) {
    players.erase(
        std::remove_if(players.begin(), players.end(),
            [clientID](const Player& p) {
                return p.getId() == clientID;
            }),
        players.end()
    );
}

json GameState::toJSON() const {
    json result;

    result["currentPlayerID"] = currentPlayerID;

    json playersJSON = json::array();
    for (int i = 0; i < (int)players.size(); i++) {
        const Player& p = players.at(i);
        json playerJSON = {
            {"id",       p.getId()},
            {"name",     p.playerName},
            {"money",    p.getMoney()},
            {"position", p.getPosition()},
            {"inJail",   p.checkIfInJail()},
            {"isReady",  p.checkIsReady()}
        };
        playersJSON.push_back(playerJSON);
    }
    result["players"] = playersJSON;

    return result;
}




