#pragma once
#include "../libs/json/json.hpp"

using json = nlohmann::json;

class MessageBuilder {
public:
    // Construit une réponse directe à un client
    static json buildResponse(int mainID, int subID, 
                       bool erreur, const json& data);

    // Construit une réponse d'erreur standard
    static json buildError(int mainID, int subID,
                    int codeErreur, const std::string& messageErreur);
};
