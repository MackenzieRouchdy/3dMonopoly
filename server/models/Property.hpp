#pragma once

#include "Properties.hpp"
#include "OwnableTile.hpp"
#include "ColorGroup.hpp"
#include "GameState.hpp"
#include "json.hpp"
#include <string>

using json = nlohmann::json;

class Property : public OwnableTile{
private:
    std::string propertyNameString; 
    int propertyID;
    int baseRent;
    int housePrice;
    int houseCount;
    int price;
    int rent[4] = {25, 50, 100, 200}; 
    int hotelRent; 
    int index;
    int ownerId = -1;
    bool hasHotel;
    ColorGroup color;  
    

public:
    
    Properties propertyName;

    int getPropertyID() const;
    void setOwner(int id);
    int getOwnerId() const;
    int getCurrentRent(GameState& game);
    void addHouse();
    int getHouseCount() const;
    int getBaseRent() const;
    int getHousePrice() const;
    void incrementHouseCount();
    int getPrice();

    ColorGroup getColor();
    
    json toJSON();
};
