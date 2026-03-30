#pragma once

#include <string>

#include "json.hpp"
#include "Message.hpp"

using json = nlohmann::json;

class MessageParser {
public:
    static Message parse(const std::string& message, int clientID);
};
