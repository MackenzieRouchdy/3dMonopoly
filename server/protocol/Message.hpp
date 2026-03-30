#pragma once
#include "../libs/json/json.hpp"

using json = nlohmann::json;

struct Message {
    int mainID;
    int subID;
    int clientID;
    json data;
    
    Message() : mainID(0), subID(0), data(json::object()) {}
    
    Message(int mID, int sID, int cID, json p) 
        : mainID(mID), subID(sID), clientID(cID), data(p) {}
};
