#pragma once
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct Message {
    int clientID;
    int mainID;
    int subID;
    json payload;
    
    Message() : clientID(-1), mainID(0), subID(0), payload(json::object()) {}
    
    Message(int cID, int mID, int sID, json p) 
        : clientID(cID), mainID(mID), subID(sID), payload(p) {}
};
