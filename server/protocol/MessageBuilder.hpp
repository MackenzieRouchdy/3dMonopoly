#pragma once
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class MessageBuild {
public:
    // Toutes les méthodes sont statiques pour être appelées sans instancier la classe
    static json buildResponse(int mainID, int subID, bool erreur, const json& data);
    static json buildSnapshot(int mainID, int subID, bool erreur, const json& data);
    static json buildEvent(int mainID, int subID, bool erreur, const json& data);
};
