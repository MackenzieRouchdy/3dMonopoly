#include "Player.hpp"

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
    if (amount >= 0) {
        money -= amount;
        return;
    } 
    throw std::runtime_error("impossible de retirer de l'argent négatif");
}

void Player::setIsReady() {
    this->isReady = true;
}

void Player::setNotReady() {
    this->isReady = false;
}

bool Player::checkIsReady() {
    return isReady;
}

void Player::setHasRolledDice(bool state) {
    this->hasRolledDice = state;
}

bool Player::getHasRolledDice() {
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

int Player::getDoubleCount() {
    return this->doubleCount;
}

void Player::resetDoubleCount() {
    this->doubleCount = 0;
}

bool Player::getIsEliminated() {
    return this->isEliminated;
}

void Player::incrementTurnsInJail() {
    this->jailTime++;
}

int Player::getMoney() {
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
}#include "Player.hpp"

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
    if (amount >= 0) {
        money -= amount;
        return;
    } 
    throw std::runtime_error("impossible de retirer de l'argent négatif");
}

void Player::setIsReady() {
    this->isReady = true;
}

void Player::setNotReady() {
    this->isReady = false;
}

bool Player::checkIsReady() {
    return isReady;
}

void Player::setHasRolledDice(bool state) {
    this->hasRolledDice = state;
}

bool Player::getHasRolledDice() {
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

int Player::getDoubleCount() {
    return this->doubleCount;
}

void Player::resetDoubleCount() {
    this->doubleCount = 0;
}

bool Player::getIsEliminated() {
    return this->isEliminated;
}

void Player::incrementTurnsInJail() {
    this->jailTime++;
}

int Player::getMoney() {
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
