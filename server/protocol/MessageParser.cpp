#include "MessageParser.hpp"

#include "MessageParser.hpp"

json MessageParser::handleMessage(const std::string message) {
    return json::parse(message);
}; 


void MessageParser::assignValues(const json parsedMSG) {
    this->mainID = parsedMSG["mainID"];
    this->subID = parsedMSG["subID"];
    this->payload = parsedMSG["data"];
};


