#include "MessageValidator.hpp"
#include <iostream>

bool MessageValidator::validate(const json& msg) {
    // Règle 1 : mainID, subID, data doivent exister
    if (!msg.contains("mainID") || !msg.contains("subID") || !msg.contains("data")) {
        std::cerr << "[MessageValidator] Champs obligatoires manquants\n";
        return false;
    }

    // Règle 2 : mainID doit être un entier
    if (!msg["mainID"].is_number_integer() || !msg["subID"].is_number_integer()) {
        std::cerr << "[MessageValidator] mainID ou subID n'est pas un entier\n";
        return false;
    }

    int mainID = msg["mainID"].get<int>();

    // Règle 3 : mainID doit être entre 1 et 3
    if (mainID < 1 || mainID > 3) {
        std::cerr << "[MessageValidator] mainID invalide : " << mainID << "\n";
        return false;
    }

    // Règle 4 : vérification spécifique selon mainID
    if (mainID == 1) return validateAuth(msg);
    if (mainID == 2) return validateLobby(msg);
    if (mainID == 3) return validateGame(msg);

    return false;
}

bool MessageValidator::validateAuth(const json& msg) {
    int subID = msg["subID"].get<int>();
    const json& data = msg["data"];

    if (subID == 1 || subID == 3) {
        // LOGIN et REGISTER nécessitent username et password
        if (!data.contains("username") || !data.contains("password")) {
            std::cerr << "[MessageValidator] LOGIN/REGISTER : username ou password manquant\n";
            return false;
        }
    }
    // LOGOUT (subID=2) n'a pas de champs obligatoires
    return true;
}

bool MessageValidator::validateLobby(const json& msg) {
    int subID = msg["subID"].get<int>();
    const json& data = msg["data"];

    if (subID == 1) { // CREATE_LOBBY
        if (!data.contains("clientID") || !data.contains("lobbyName") || !data.contains("maxPlayers")) {
            std::cerr << "[MessageValidator] CREATE_LOBBY : champs manquants\n";
            return false;
        }
    } else if (subID == 2) { // JOIN_LOBBY
        if (!data.contains("clientID") || !data.contains("MatchID") || !data.contains("username")) {
            std::cerr << "[MessageValidator] JOIN_LOBBY : champs manquants\n";
            return false;
        }
    } else if (subID == 3 || subID == 4) { // LEAVE_LOBBY, START_GAME
        if (!data.contains("clientID") || !data.contains("MatchID")) {
            std::cerr << "[MessageValidator] LEAVE/START : champs manquants\n";
            return false;
        }
    }
    return true;
}

bool MessageValidator::validateGame(const json& msg) {
    int subID = msg["subID"].get<int>();
    const json& data = msg["data"];

    // ROLL_DICE et END_TURN nécessitent clientID et MatchID
    if (!data.contains("clientID") || !data.contains("MatchID")) {
        std::cerr << "[MessageValidator] Game : clientID ou MatchID manquant\n";
        return false;
    }

    if (subID == 2) { // BUY_PROPERTY nécessite aussi propertyID
        if (!data.contains("propertyID")) {
            std::cerr << "[MessageValidator] BUY_PROPERTY : propertyID manquant\n";
            return false;
        }
    }
    return true;
}
