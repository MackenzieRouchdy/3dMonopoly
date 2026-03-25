#pragma once
#include "../libs/json/json.hpp"
#include <string>

using json = nlohmann::json;

class MessageParser {
    public:
        int mainID;
        int subID; 
        json payload;
    
        json handleMessage(const std::string message);
        void assignValues(const json parsedMSG);
};
