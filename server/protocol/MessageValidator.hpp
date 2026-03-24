#pragma once
#include "../libs/json/json.hpp"
#include <string>

using json = nlohmann::json;

#include "Message.hpp"

class MessageValidator {
public:
    // Valide la structure générale du message
    // Retourne true si valide, false sinon
    static bool validate(const json& msg);

private:
    // Vérifie les champs spécifiques selon mainID et subID
    bool validateAuth(const json& msg);    // mainID = 1
    bool validateLobby(const json& msg);   // mainID = 2
    bool validateGame(const json& msg);    // mainID = 3
};
