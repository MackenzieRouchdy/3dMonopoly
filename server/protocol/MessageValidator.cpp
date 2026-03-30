#include "MessageValidator.hpp"
#include <iostream>

bool MessageValidator::validate(const Message& msg) {
    // mainID must be between 1 and 3
    if (msg.mainID < 1 || msg.mainID > 3) {
        std::cerr << "[MessageValidator] Invalid mainID: " << msg.mainID << "\n";
        return false;
    }

    // Specific verification based on mainID
    if (msg.mainID == 1) return validateAuth(msg);
    if (msg.mainID == 2) return validateLobby(msg);
    if (msg.mainID == 3) return validateGame(msg);

    return true;
}

bool MessageValidator::validateAuth(const Message& msg) {
    if (msg.subID == 1 || msg.subID == 3) {
        // LOGIN and REGISTER require a username and a password
        if (!msg.data.contains("username") || !msg.data.contains("password")) {
            std::cerr << "[MessageValidator] LOGIN/REGISTER: Missing username or password\n";
            return false;
        }
    }
    // LOGOUT (subID=2) has no mandatory fields in its data payload
    return true;
}

bool MessageValidator::validateLobby(const Message& msg) {
    if (msg.subID == 1) { // CREATE_LOBBY
        if (!msg.data.contains("lobbyName") || !msg.data.contains("maxPlayers")) {
            std::cerr << "[MessageValidator] CREATE_LOBBY: Missing fields\n";
            return false;
        }
    } else if (msg.subID == 2) { // JOIN_LOBBY
        if (!msg.data.contains("MatchID") || !msg.data.contains("username")) {
            std::cerr << "[MessageValidator] JOIN_LOBBY: Missing fields\n";
            return false;
        }
    } else if (msg.subID == 3 || msg.subID == 4) { // LEAVE_LOBBY, START_GAME
        if (!msg.data.contains("MatchID")) {
            std::cerr << "[MessageValidator] LEAVE/START: Missing fields\n";
            return false;
        }
    }
    return true;
}

bool MessageValidator::validateGame(const Message& msg) {
    // We no longer check clientID here since it's handled by the Message struct/Server
    if (!msg.data.contains("MatchID")) {
        std::cerr << "[MessageValidator] Game: Missing MatchID\n";
        return false;
    }

    if (msg.subID == 2) { // Actions requiring a property (e.g., BUY_PROPERTY)
        if (!msg.data.contains("propertyID")) {
            std::cerr << "[MessageValidator] BUY_PROPERTY: Missing propertyID\n";
            return false;
        }
    }
    return true;
}
