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

void Player::setNotReady()
{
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

void Player::placeInJail() {
    this->inJail = false;
}

void Player::freeFromJail()  {
    this->inJail = false;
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