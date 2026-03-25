#pragma once
#include "json.hpp"

using json = nlohmann::json;

struct Message {
    int mainID;
    int subID;
    json data;
    
    Message() : mainID(0), subID(0), data(json::object()) {}
    
    Message(int mID, int sID, json p) 
        : mainID(mID), subID(sID), data(p) {}
};
