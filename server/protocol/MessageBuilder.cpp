#include "MessageBuilder.hpp"
#include <iostream>

json MessageBuilder::buildResponse(int mainID, int subID,
                                    bool erreur, const json& data) {
    return {
        {"mainID", mainID},
        {"subID",  subID},
        {"erreur", erreur},
        {"data",   data}
    };
}

json MessageBuilder::buildError(int mainID, int subID,
                                 int codeErreur,
                                 const std::string& messageErreur) {
    return {
        {"mainID", mainID},
        {"subID",  subID},
        {"erreur", true},
        {"data", {
            {"codeErreur",    codeErreur},
            {"messageErreur", messageErreur}
        }}
    };
}
