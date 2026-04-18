#include "Match.hpp"
#include "Player.hpp"
#include "UtilityTile.hpp"
#include "StationTile.hpp"
#include "StreetTile.hpp"
#include "StateWaiting.hpp"
#include "StatePlaying.hpp"
#include "GameState.hpp"
#include <iostream>

Match::Match(int matchId, int ownerId, std::string username, int mapID, int numberTurn, int moneyStart)
    : id(matchId), state(std::make_unique<StateWaiting>()), clientOwnerId(ownerId),
    mapID(mapID), numberTurn(numberTurn), moneyStart(moneyStart) {
        gameState.addPlayer(ownerId, username, moneyStart);
    }

Match::~Match() {}

void Match::removePlayer(int clientID) {
    gameState.removePlayer(clientID);
}

void Match::setState(std::unique_ptr<IMatchState> newState) {
    state = std::move(newState);
}

IMatchState& Match::getState() const {
    return *state;
}

const GameState& Match::getGameState() const {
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
    gameState.addPlayer(clientID, username, moneyStart);
    return true;
}

void Match::setPlayerReady(int clientID) {
    gameState.getPlayer(clientID).setIsReady();
}

int Match::getCurrentPlayerID() const {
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

ETileType Match::getETileType(int position) {
    return gameState.getBoard().at(position)->getType();
}

int Match::calculateRent(int position) {
    auto& tile = gameState.getBoard().at(position);
    
    if (auto ownable = std::dynamic_pointer_cast<IOwnableTile>(tile)) {
        return ownable->getCurrentRent(gameState);
    }

    throw std::runtime_error("Cannot calculate rent for this square");
}

int Match::randomCard(ETileType tileType) {
    // 32 cartes en monopoly en total
    if (tileType == ETileType::CHANCE) {
        int index = rand() % 5; 
        return gameState.getCards().at(index);
    } else if (tileType == ETileType::COMMUNITY_CHEST) {
        int index = 5 + (rand() % 5);
        return gameState.getCards().at(index);
    } else {
        throw std::runtime_error("Pas une case de tirage de carte valide");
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
    return getProperty(propertyID).getOwnerId();
}

IOwnableTile& Match::getProperty(int propertyID) {
    return gameState.getPropertyByIndex(propertyID);
}

bool Match::canBuyHouse(int propertyID) {
    int buyerID = gameState.getCurrentPlayerID();
    auto& tile = getProperty(propertyID);

    if (auto street = dynamic_cast<StreetTile*>(&tile)) {
        bool ownerHasAllColours = gameState.ownerHasAllPropertyColors(buyerID, street->getColor());
        bool hasFewerThan4Houses = street->getHouseCount() < 4;
        bool playerHasEnoughMoney = gameState.getPlayer(buyerID).getMoney() >= street->getHousePrice();

        return ownerHasAllColours && hasFewerThan4Houses && playerHasEnoughMoney;
    }

    return false;
}   

int Match::getHousePrice(int propertyID) {
    auto& tile = getProperty(propertyID);
    if (auto street = dynamic_cast<StreetTile*>(&tile)) {
        return street->getHousePrice();
    }
    return 0;
}

void Match::addHouseToProperty(int propertyID) {
    auto& tile = getProperty(propertyID);
    if (auto street = dynamic_cast<StreetTile*>(&tile)) {
        street->incrementHouseCount();
    }
}

int Match::getPropertyPrice(int propertyID) {
    return getProperty(propertyID).getPrice();
}

void Match::setPropertyOwner(int propertyID, int clientID) {
    getProperty(propertyID).setOwnerId(clientID);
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
            {"username", p.playerName},
            {"ready", p.checkIsReady()}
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
    auto& tile = getProperty(propertyID);
    if (auto street = dynamic_cast<StreetTile*>(&tile)) {
        return street->getHouseCount();
    }
    return 0;
}

void Match::setLastDiceRoll(int roll) {
    gameState.setLastDiceRoll(roll);
}
