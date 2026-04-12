#include "Match.hpp"
#include "Player.hpp"
#include "Utilities.hpp"
#include "RailRoads.hpp"
#include "StateWaiting.hpp"
#include "StatePlaying.hpp"
#include "GameState.hpp"

Match::Match(int matchId, int ownerId, std::string username, int mapID, int numberTurn, int moneyStart)
    : id(matchId), state(nullptr), clientOwnerId(ownerId),
    mapID(mapID), numberTurn(numberTurn), moneyStart(moneyStart) {
        gameState.addPlayer(ownerId, username);
    }

Match::~Match() {}



void Match::removePlayer(int clientID) {
    gameState.removePlayer(clientID);
}

void Match::setState(std::unique_ptr<IMatchState> newState) {
    state = std::move(newState);
}

GameState& Match::getGameState() {
    return gameState;
}

std::vector<int> Match::getAllClientID() {
    std::vector<int> result;
    const std::vector<Player>& playerList = gameState.getPlayers();

    for (int i = 0; i < playerList.size(); i++) {
        result.push_back(playerList.at(i).getId());
    }

    return result;
}

void Match::removePlayerMoney(int clientID, int money) {
    gameState.getPlayer(clientID).removeMoney(money);
}

void Match::setPlayerReadyForNextTurn(int clientID) {
    gameState.getPlayer(clientID).setIsReady();
}

bool Match::areAllPlayersReady() {
    std::vector<Player>& playerList = gameState.getPlayers();
    for (int i = 0; i < playerList.size(); i++) {
        if (!playerList.at(i).checkIsReady()) {
            return false;
        }
    }

    return true;
}

int Match::getOwnerID() {
    return this->clientOwnerId;
}

void Match::start() {
    if (dynamic_cast<StateWaiting*>(state.get()) == nullptr) {
        return;
    }

    setState(std::make_unique<StatePlaying>());
}

bool Match::addPlayer(int clientID, std::string username) {
    gameState.addPlayer(clientID, username);
    return true;
}

void Match::setPlayerReady(int clientID) {
    gameState.getPlayer(clientID).setIsReady();
}

int Match::getCurrentPlayerID() {
    return gameState.getCurrentPlayerID();
}

bool Match::hasRolledDice(int clientID) {
    return gameState.getPlayer(clientID).getHasRolledDice();
}

bool Match::isPlayerInJail(int clientID) {
    return gameState.getPlayer(clientID).checkIfInJail();
}

void Match::releasePlayerFromJail(int clientID) {
    gameState.getPlayer(clientID).freeFromJail();
}

void Match::sendPlayerToJail(int clientID) {
    gameState.getPlayer(clientID).placeInJail();
}

int Match::getDoubleCount(int clientID) {
    return gameState.getPlayer(clientID).getDoubleCount();    
}

void Match::resetDoubleCount(int clientID) {
    gameState.getPlayer(clientID).resetDoubleCount();
}

void Match::setRolledDice(int clientID, bool state) {
    gameState.getPlayer(clientID).setHasRolledDice(state);

}

void Match::addPlayerMoney(int clientID, int amount) {
    gameState.getPlayer(clientID).addMoney(amount);
}

TileType Match::getTileType(int position) {
    return gameState.getBoard().at(position).type;
}

int Match::calculateRent(int position) {
    Tile* tile = &gameState.getBoard().at(position);
 
    if (Property* p = dynamic_cast<Property*>(tile)) {
        return p->getCurrentRent(gameState);
    } else if (Utilities* p = dynamic_cast<Utilities*>(tile)) {
        return p->getCurrentRent(gameState);
    } else if (RailRoads* p = dynamic_cast<RailRoads*>(tile)) {
        return p->getCurrentRent(gameState);
    }

    throw std::runtime_error("Cannot calculate rent for this square");
}

int Match::randomCard(TileType tileType) {
    // 32 cartes en monopoly en total
    if (tileType == TileType::Chance) {
        int r = 100 + (rand() % 16);
        return gameState.getCards().at(r);
    } else if (tileType == TileType::CommunityChest) {
        int r = 200 + (rand() % 16);
        return gameState.getCards().at(r);
    } else {
        throw std::runtime_error("Pas une valide case");
    }
}

void Match::incrementTurnsInJail(int clientID) {
    gameState.getPlayer(clientID).incrementTurnsInJail();
}

void Match::nextTurn() {
    gameState.nextTurn();
}

bool Match::isEveryoneReadyForNextTurn() {
    std::vector<Player>& players = gameState.getPlayers();
    int size = players.size();

    for (int i = 0; i < size; i++) {
        if(!players.at(i).checkIsReady()) {
            return false;
        }
    }
    return true;
}

int Match::getPropertyOwner(int propertyID) {

    int ownerID = getProperty(propertyID).getOwnerId();

    if (ownerID == -1) {
        throw std::runtime_error("Pas de owner");
    }      
    return ownerID;       
}

Property& Match::getProperty(int propertyID) {
    return gameState.getPropertyByID(propertyID);
}

bool Match::canBuyHouse(int propertyID) {
    bool ownerHasAllColours = false;
    bool hasFewerThan4Houses = false;
    bool playerHasEnoughMoney = false;

    int buyerID = gameState.getCurrentPlayerID();
    Property& property = getProperty(propertyID);


    if(gameState.ownerHasAllPropertyColors(buyerID, property.getColor())) {
        ownerHasAllColours = true;
    }

    if(property.getHouseCount() < 4) {
        hasFewerThan4Houses = true;
    }

    int budget = gameState.getPlayer(buyerID).getMoney();

    if(budget >= property.getHousePrice()) {
        playerHasEnoughMoney = true;
    }
    
    if(ownerHasAllColours && hasFewerThan4Houses && playerHasEnoughMoney) {
        return true;
    } 

    return false;
}   

int Match::getHousePrice(int propertyID) {
    return gameState.getPropertyByID(propertyID).getHousePrice();
}

void Match::addHouseToProperty(int propertyID) {
    Property& p = gameState.getPropertyByID(propertyID);
    p.incrementHouseCount();
}

int Match::getPropertyPrice(int propertyID) {
    Property& p = gameState.getPropertyByID(propertyID);

    return p.getPrice();
}

void Match::setPropertyOwner(int propertyID, int clientID) {
    Property& p = gameState.getPropertyByID(propertyID);
    p.setOwner(clientID);
}

int Match::getPlayerMoney(int clientID) {
    return gameState.getPlayer(clientID).getMoney();
}

// TO FINISH
int Match::getMapID() {
    return mapID;
}

int Match::getNumberTurn() {
    return numberTurn;
}

int Match::getMoneyStart() {
    return moneyStart;
}

json Match::getPlayersJSON() {
    json data = json::array();

    for (const Player& p : gameState.getPlayers()) {
        data.push_back({
            {"clientID", p.getId()}, 
            {"username", p.playerName}
        });
    }

    return data;
}


int Match::getTurnsInJail(int clientID) {
    return gameState.getPlayer(clientID).getJailTime();
}

int Match::getPlayerPosition(int clientID) {
    return gameState.getPlayer(clientID).getPosition();
}

void Match::setPlayerPosition(int clientID, int position) {
    gameState.getPlayer(clientID).setPosition(position);
}

void Match::incrementDoubleCount(int clientID) {
    gameState.getPlayer(clientID).incrementDoubleCount();
}

void Match::giveGetOutOfJailCard(int clientID, int cardID) {
    gameState.getPlayer(clientID).cards.push_back(cardID);
}

int Match::getPropertyHouseCount(int propertyID) {
    return getProperty(propertyID).getHouseCount();
}
