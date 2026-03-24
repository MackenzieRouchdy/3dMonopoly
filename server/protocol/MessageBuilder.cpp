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

json MessageBuilder::buildSnapshot(bool erreur, const json& data) {
    // Snapshot : mainID=4, subID=1 toujours
    return {
        {"mainID", 4},
        {"subID",  1},
        {"erreur", erreur},
        {"data",   {{"state", data}}}
    };
}

json MessageBuilder::buildEvent(bool erreur, const json& data) {
    // Event : mainID=4, subID=2 toujours
    return {
        {"mainID", 4},
        {"subID",  2},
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
