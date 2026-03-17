#pragma once
#include "../libs/json/json.hpp"
#include <string>

using json = nlohmann::json;

class MessageParser {
    public:
        json handleMessage(const std::string message);
        void assignValues(const json parsedMSG);
        int mainID;
        int subID; 
        json payload;
};
