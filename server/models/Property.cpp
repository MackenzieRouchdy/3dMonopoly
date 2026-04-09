#include "Property.hpp"

void Property::setOwner(int id) {
    this->ownerId = id;
}

int Property::getCurrentRent(GameState& game) {


    if (hasHotel) {
        return hotelRent;
    }
    
    switch (houseCount)
    {
        case 0:
            if (game.ownerHasAllPropertyColors(ownerId, color)) {
                return baseRent * 2;
            }
            return baseRent;
        case 1:
            return rent[0];
        case 2:
            return rent[1];
        case 3:
            return rent[2];
        case 4:
            return rent[3];
        default:
            throw std::runtime_error("Erreur");
    }
}

void Property::addHouse() {
    if(houseCount < 4 && !hasHotel) {
        houseCount++;
    }
}

ColorGroup Property::getColor() {
    return this->color;
}

int Property::getOwnerId() const {
    return this->ownerID;
}

int Property::getPropertyID() const {
    return this->propertyID;
}

int Property::getHouseCount() const {
    return this->houseCount;
}

int Property::getBaseRent() const {
    return this->baseRent;
}

int Property::getHousePrice() const {
    return this->housePrice;
}

void Property::incrementHouseCount() {
    this->houseCount++;
}

int Property::getPrice() {
    return this->price;
}