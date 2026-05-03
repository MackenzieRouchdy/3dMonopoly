#include "Player.hpp"
#include <stdexcept>

void Player::move(int cases) {
    const int BOARD_SIZE = 40;
    position = (position + cases) % BOARD_SIZE;
    if (position < 0) position += BOARD_SIZE;
}

void Player::addMoney(int amount) {
    if (amount >= 0) {
        money += amount;
        return;
    } 
    throw std::runtime_error("impossible d'ajouter de l'argent négatif");
}

void Player::removeMoney(int amount) {
    if (amount < 0) 
        throw std::runtime_error("impossible de retirer de l'argent négatif");
    
    money -= amount;
    if (money < 0) {
        // Faillite : le joueur n'a plus assez pour payer
        isEliminated = true;
        money = 0;
    }
}

void Player::setIsReady() {
    this->isReady = true;
}

void Player::setNotReady() {
    this->isReady = false;
}

bool Player::checkIsReady() const {
    return isReady;
}

void Player::setHasRolledDice(bool state) {
    this->hasRolledDice = state;
}

bool Player::getHasRolledDice() const {
    return this->hasRolledDice;
}

int Player::getId() const {
    return this->id;
}

// ─── Correction du bug ────────────────────────────────────────────────
// Avant : this->inJail = false  ← bug, le joueur n'était jamais mis en prison
// Après : this->inJail = true   ← correct
void Player::placeInJail() {
    this->inJail = true;    // le joueur EST en prison
    this->jailTime = 0;     // compteur repart à zéro
    this->position = 10;    // case prison sur le plateau Monopoly
}

void Player::freeFromJail() {
    this->inJail = false;
    this->jailTime = 0;     // remet le compteur à zéro à la sortie
}

bool Player::checkIfInJail() const {
    return this->inJail;
}

void Player::incrementDoubleCount() {
    this->doubleCount++;
}

int Player::getDoubleCount() const {
    return this->doubleCount;
}

void Player::resetDoubleCount() {
    this->doubleCount = 0;
}

bool Player::getIsEliminated() const {
    return this->isEliminated;
}

void Player::incrementTurnsInJail() {
    this->jailTime++;
}

int Player::getMoney() const {
    return this->money;
}

// ─── Nouveaux getters/setters ─────────────────────────────────────────

// Retourne la position du joueur sur le plateau (0 à 39)
int Player::getPosition() const {
    return this->position;
}

// Place le joueur directement à une position précise
// Utilisé par Match::setPlayerPosition()
void Player::setPosition(int pos) {
    this->position = pos;
}

// Retourne le nombre de tours passés en prison
// Utilisé par Match::getTurnsInJail()
int Player::getJailTime() const {
    return this->jailTime;
}

bool Player::isBankrupt() const {
    return this->money < 0;
}

int Player::getUserID() const {
    return userID;
}

void Player::setUserID(int userID) {
    this->userID = userID;
}

int Player::getClientID() const {
    return clientID;
}

void Player::setClientID(int clientID) {
    this->id = clientID;
    this->clientID = clientID;
}

void Player::setConnected(bool value) {
    connected = value;
}

bool Player::isConnected() const {
    return connected;
}
