#include "Match.hpp"
#include "Player.hpp"
#include "UtilityTile.hpp"
#include "StationTile.hpp"
#include "StreetTile.hpp"
#include "StateWaiting.hpp"
#include "StatePlaying.hpp"
#include "GameState.hpp"
#include "StreetTile.hpp"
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

bool Match::hasRolledDice(int clientID) const {
    return gameState.getPlayer(clientID).getHasRolledDice();
}

bool Match::isPlayerInJail(int clientID) const {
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

const IOwnableTile& Match::getProperty(int propertyID) const {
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

int Match::getPlayerMoney(int clientID) const {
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

returnExecute Match::canRollDice(int playerId) const {
    if (!hasPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
    }

    if (!isPlaying()) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
    }

    if (!isPlayerActive(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
    }

    if (!isCurrentPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
    }

    if (gameState.getTurnPhase() != GameState::TurnPhase::BEFORE_ROLL ) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
    }

    if (hasRolledDice(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
    }

    if (hasPendingResolution()) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
    }

    if (isPlayerInJail(playerId) && !canPlayerAttemptJailRoll(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
    }

    return returnExecute::success();
}

bool Match::hasPlayer(int playerId) const
{
    const auto& players = gameState.getPlayers();

    return std::any_of(players.begin(), players.end(),
        [playerId](const Player& p) {
            return p.getId() == playerId;
        });
}

bool Match::isCurrentPlayer(int playerId) const
{
    return getCurrentPlayerID() == playerId;
}

bool Match::isPlayerActive(int playerId) const
{
    if (!hasPlayer(playerId)) {
        return false;
    }

    const Player& player = gameState.getPlayer(playerId);
    return !player.isBankrupt();
}

bool Match::isPlaying() const
{
    return dynamic_cast<StatePlaying*>(state.get()) != nullptr;
}

bool Match::hasPendingResolution() const
{
    GameState::TurnPhase phase = gameState.getTurnPhase();

    return phase == GameState::TurnPhase::JAIL_CHOICE
        || phase == GameState::TurnPhase::AFTER_ROLL
        || phase == GameState::TurnPhase::WAITING_NEXT_TURN;
}

bool Match::isValidPropertyId(int propertyId) const
{
    if (propertyId < 0) {
        return false;
    }

    const auto& board = gameState.getBoard();
    return propertyId < static_cast<int>(board.size());
}

bool Match::playerOwnsProperty(int playerId, int propertyId) const
{
    if (!hasPlayer(playerId) || !isValidPropertyId(propertyId)) {
        return false;
    }

    const IOwnableTile& property = getProperty(propertyId);
    return property.getOwnerId() == playerId;
}

bool Match::playerOwnsFullColorGroup(int playerId, int propertyId) const
{
    if (!playerOwnsProperty(playerId, propertyId)) {
        return false;
    }

    const auto& board = gameState.getBoard();
    const auto& tile = board.at(propertyId);

    const StreetTile* targetProperty = dynamic_cast<const StreetTile*>(tile.get());
    if (targetProperty == nullptr) {
        return false;
    }

    EColorGroup color = targetProperty->getColor();

    for (size_t i = 0; i < board.size(); ++i) {
        const auto& currentTile = board.at(i);
        const StreetTile* street = dynamic_cast<const StreetTile*>(currentTile.get());

        if (street != nullptr && street->getColor() == color) {
            if (street->getOwnerId() != playerId) {
                return false;
            }
        }
    }

    return true;
}

bool Match::canPlayerAfford(int playerId, int amount) const
{
    if (!hasPlayer(playerId)) {
        return false;
    }

    return getPlayerMoney(playerId) >= amount;
}

bool Match::playerHasCard(int playerId, int cardId) const
{
    
}

bool Match::canPlayerAttemptJailRoll(int playerId) const
{
    
}





