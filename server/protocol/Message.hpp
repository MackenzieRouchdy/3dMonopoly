#pragma once
#include "json.hpp"

using json = nlohmann::json;

struct Message {
    int clientID;
    int mainID;
    int subID;
    json data;
    
    Message() : clientID(-1), mainID(0), subID(0), data(json::object()) {}
    
    Message(int cID, int mID, int sID, json p) 
        : clientID(cID), mainID(mID), subID(sID), data(p) {}
};
