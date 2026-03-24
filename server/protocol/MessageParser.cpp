#include "MessageParser.hpp"
#include <iostream>

json MessageParser::handleMessage(const std::string message) {
    try {
        return json::parse(message);
    } catch (nlohmann::json::parse_error& e) {
        std::cerr << "[MessageParser] JSON invalide : " << e.what() << "\n";
        throw; // on relance pour que le serveur puisse gérer
    }
}

void MessageParser::assignValues(const json parsedMSG) {
    try {
        this->mainID = parsedMSG.at("mainID");
        this->subID  = parsedMSG.at("subID");
        this->payload = parsedMSG.at("data");
    } catch (nlohmann::json::exception& e) {
        std::cerr << "[MessageParser] Champ manquant : " << e.what() << "\n";
        throw;
    }
}
