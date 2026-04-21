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
    bool wasOwner = isOwner(clientID);

    gameState.removePlayer(clientID);

    if (wasOwner) {
        const auto& players = gameState.getPlayers();

        if (!players.empty()) {
            clientOwnerId = players.front().getId();
        }
    }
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
    beginTurn();
}

void Match::resetAllPlayersReady() {
    for (auto& p : gameState.getPlayers()) {
        p.setNotReady(); // or setIsReady(false)
    }
}

void Match::removePlayerCard(int playerId, int cardId) {
    if (!hasPlayer(playerId)) {
        return;
    }

    Player& player = gameState.getPlayer(playerId);
    auto& cards = player.cards;

    auto it = std::find(cards.begin(), cards.end(), cardId);
    if (it != cards.end()) {
        cards.erase(it);
    }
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

int Match::getTurnsInJail(int clientID) const {
    return gameState.getPlayer(clientID).getJailTime();
}

int Match::getPlayerPosition(int clientID) const {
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

    if (hasRolledDice(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
    }

    if (isPlayerInJail(playerId)) {
        if (gameState.getTurnPhase() != GameState::TurnPhase::JAIL_CHOICE) {
            return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
        }

        if (!canPlayerAttemptJailRoll(playerId)) {
            return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
        }
    } else {
        if (gameState.getTurnPhase() != GameState::TurnPhase::BEFORE_ROLL) {
            return returnExecute::failure(Codes::ErrorCode::CANNOT_ROLL_DICE);
        }
    }

    return returnExecute::success();
}

returnExecute Match::canBuildHouse(int playerId, int propertyId) const {
    if (!hasPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    if (!isPlaying()) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    if (!isPlayerActive(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    if (!isCurrentPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    if (!isValidPropertyId(propertyId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    if (gameState.getTurnPhase() != GameState::TurnPhase::BUILD_CHOICE) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    const IOwnableTile& property = getProperty(propertyId);
    const StreetTile* street = dynamic_cast<const StreetTile*>(&property);

    if (street == nullptr) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    if (!playerOwnsProperty(playerId, propertyId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    if (!playerOwnsFullColorGroup(playerId, propertyId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    if (street->getHouseCount() >= 5) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    if (!respectsEvenBuildingRule(propertyId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    if (!canPlayerAfford(playerId, street->getHousePrice())) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_HOUSE);
    }

    return returnExecute::success();
}

returnExecute Match::canBuyProperty(int playerId, int propertyId) const {
    if (!hasPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
    }

    if (!isPlaying()) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
    }

    if (!isPlayerActive(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
    }

    if (!isCurrentPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
    }

    if (!isValidPropertyId(propertyId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
    }

    if (!isPlayerOnProperty(playerId, propertyId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
    }

    if (gameState.getTurnPhase() != GameState::TurnPhase::PROPERTY_CHOICE) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
    }

    const auto& board = gameState.getBoard();
    const auto& tile = board.at(propertyId);

    const IOwnableTile* ownable = dynamic_cast<const IOwnableTile*>(tile.get());
    if (ownable == nullptr) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
    }

    if (ownable->getOwnerId() != -1) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
    }

    if (!canPlayerAfford(playerId, ownable->getPrice())) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_BUY_PROPERTY);
    }

    return returnExecute::success();
}

returnExecute Match::canEndTurn(int playerId) const {
    if (!hasPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_END_TURN);
    }

    if (!isPlaying()) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_END_TURN);
    }

    if (!isPlayerActive(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_END_TURN);
    }

    if (!isCurrentPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_END_TURN);
    }

    GameState::TurnPhase phase = gameState.getTurnPhase();

    if (phase == GameState::TurnPhase::BEFORE_ROLL) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_END_TURN);
    }

    if (phase == GameState::TurnPhase::JAIL_CHOICE) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_END_TURN);
    }

    if (phase == GameState::TurnPhase::PROPERTY_CHOICE) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_END_TURN);
    }

    if (phase == GameState::TurnPhase::CARD_CHOICE) {
    return returnExecute::failure(Codes::ErrorCode::CANNOT_END_TURN);
    }

    return returnExecute::success();
}

returnExecute Match::canGetOutJail(int playerId, const json& data) const {
    if (!hasPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
    }

    if (!isPlaying()) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
    }

    if (!isPlayerActive(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
    }

    if (!isCurrentPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
    }

    if (!isPlayerInJail(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
    }

    if (gameState.getTurnPhase() != GameState::TurnPhase::JAIL_CHOICE) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
    }

    if (!data.contains("method") || !data["method"].is_string()) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
    }

    std::string method = data["method"];

    if (method == "pay") {
        constexpr int jailFee = 50;

        if (!canPlayerAfford(playerId, jailFee)) {
            return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
        }

        return returnExecute::success();
    }

    if (method == "card") {
        if (!data.contains("cardId") || !data["cardId"].is_number_integer()) {
            return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
        }

        int cardId = data["cardId"];

        if (!playerHasCard(playerId, cardId)) {
            return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
        }

        return returnExecute::success();
    }

    return returnExecute::failure(Codes::ErrorCode::CANNOT_GET_OUT_JAIL);
}

returnExecute Match::canReadyNextTurn(int playerId) const {
    if (!hasPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_READY_NEXT_TURN);
    }

    if (!isPlaying()) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_READY_NEXT_TURN);
    }

    if (!isPlayerActive(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_READY_NEXT_TURN);
    }

    if (gameState.getTurnPhase() != GameState::TurnPhase::WAITING_NEXT_TURN_READY) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_READY_NEXT_TURN);
    }

    const Player& player = gameState.getPlayer(playerId);
    if (player.checkIsReady()) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_READY_NEXT_TURN);
    }

    return returnExecute::success();
}

returnExecute Match::canUseCard(int playerId, int cardId, const json& data) const {
    if (!hasPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_USE_CARD);
    }

    if (!isPlaying()) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_USE_CARD);
    }

    if (!isPlayerActive(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_USE_CARD);
    }

    // Optional: if cards are turn-restricted
    if (!isCurrentPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_USE_CARD);
    }

    // Phase check
    auto phase = gameState.getTurnPhase();

    if (phase != GameState::TurnPhase::CARD_CHOICE &&
        phase != GameState::TurnPhase::JAIL_CHOICE) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_USE_CARD);
    }

    // Card existence
    if (!isValidCardId(cardId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_USE_CARD);
    }

    // Player must have the card
    if (!playerHasCard(playerId, cardId)) {
        return returnExecute::failure(Codes::ErrorCode::CANNOT_USE_CARD);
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
    if (!hasPlayer(playerId)) {
        return false;
    }

    const Player& player = gameState.getPlayer(playerId);
    return std::find(player.cards.begin(), player.cards.end(), cardId) != player.cards.end();
}

bool Match::canPlayerAttemptJailRoll(int playerId) const
{
    if (!hasPlayer(playerId)) {
        return false;
    }

    if (!isPlayerInJail(playerId)) {
        return false;
    }

    return getTurnsInJail(playerId) < 3;
}

bool Match::respectsEvenBuildingRule(int propertyId) const {
    if (!isValidPropertyId(propertyId)) {
        return false;
    }

    const auto& board = gameState.getBoard();
    const StreetTile* targetStreet = dynamic_cast<const StreetTile*>(board.at(propertyId).get());

    if (targetStreet == nullptr) {
        return false;
    }

    EColorGroup color = targetStreet->getColor();
    int targetHouseCount = targetStreet->getHouseCount();

    for (const auto& tile : board) {
        const StreetTile* street = dynamic_cast<const StreetTile*>(tile.get());

        if (street != nullptr && street->getColor() == color) {
            if (street->getHouseCount() < targetHouseCount) {
                return false;
            }
        }
    }

    return true;
}

bool Match::isPlayerOnProperty(int playerId, int propertyId) const {
    if (!hasPlayer(playerId) || !isValidPropertyId(propertyId)) {
        return false;
    }

    return getPlayerPosition(playerId) == propertyId;
}

bool Match::isValidCardId(int cardId) const {
    const auto& cards = gameState.getCards();
    return cardId >= 0 && cardId < static_cast<int>(cards.size());
}

bool Match::isWaiting() const
{
    return dynamic_cast<StateWaiting*>(state.get()) != nullptr;
}

bool Match::playerIsInLobby(int playerId) const
{
    return hasPlayer(playerId);
}

bool Match::isOwner(int playerId) const
{
    return clientOwnerId == playerId;
}
// a changer
bool Match::isLobbyFull() const
{
    return gameState.getPlayers().size() >= 4;
}

bool Match::hasMinimumPlayersToStart() const
{
    return gameState.getPlayers().size() >= 2;
}

bool Match::allPlayersReadyToStart() const
{
    const auto& players = gameState.getPlayers();

    if (players.empty()) {
        return false;
    }

    for (const Player& p : players) {
        if (!p.checkIsReady()) {
            return false;
        }
    }

    return true;
}

void Match::setOwner(int playerId)
{
    clientOwnerId = playerId;
}

returnExecute Match::canJoinLobby(int playerId, const json& data) const
{
    if (!isWaiting()) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_JOIN);
    }

    if (playerIsInLobby(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_JOIN);
    }

    if (isLobbyFull()) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_JOIN);
    }

    return returnExecute::success();
}

returnExecute Match::canLeaveLobby(int playerId) const
{
    if (!isWaiting()) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_LEAVE);
    }

    if (!playerIsInLobby(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_LEAVE);
    }

    return returnExecute::success();
}

returnExecute Match::canReadyLobby(int playerId) const
{
    if (!isWaiting()) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_BE_READY);
    }

    if (!playerIsInLobby(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_BE_READY);
    }

    const Player& player = gameState.getPlayer(playerId);
    if (player.checkIsReady()) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_BE_READY);
    }

    return returnExecute::success();
}

returnExecute Match::canStartGame(int playerId) const
{
    if (!isWaiting()) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_LAUNCH);
    }

    if (!hasPlayer(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_LAUNCH);
    }

    if (!isOwner(playerId)) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_LAUNCH);
    }

    if (!hasMinimumPlayersToStart()) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_LAUNCH);
    }

    if (!allPlayersReadyToStart()) {
        return returnExecute::failure(Codes::ErrorCode::IMPOSSIBLE_TO_LAUNCH);
    }

    return returnExecute::success();
}

//phases

void Match::setTurnPhase(GameState::TurnPhase phase) {
    gameState.setTurnPhase(phase);
}

void Match::beginTurn() {
    int current = getCurrentPlayerID();
    setRolledDice(current, false);
    resetDoubleCount(current);

    if (isPlayerInJail(current)) {
        setTurnPhase(GameState::TurnPhase::JAIL_CHOICE);
    } else {
        setTurnPhase(GameState::TurnPhase::BEFORE_ROLL);
    }
}

bool Match::isGameFinishedCondition() const {
    const auto& players = gameState.getPlayers();

    int activePlayers = 0;
    for (const Player& player : players) {
        if (!player.isBankrupt()) {
            ++activePlayers;
        }
    }

    return activePlayers <= 1;
}

void Match::refreshMatchState() {
    if (isGameFinishedCondition()) {
        setState(std::make_unique<StateFinished>());
    }
}
