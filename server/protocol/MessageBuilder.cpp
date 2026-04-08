#include "MessageBuilder.hpp"
#include <iostream>
#include "Code.hpp"

json MessageBuilder::buildResponse(int mainID, int subID, const json& data) {
    return {
        {"mainID", mainID},
        {"subID",  subID},
        {"erreur", false},
        {"data",   {data}}
    };
}

json MessageBuilder::buildServerPush(int eventType, const json& payload) {
    return {
        {"mainID", SERVER_PUSH},
        {"subID",  EVENT_TYPE},
        {"erreur", false},
        {"data",   {
            {"eventType", eventType},
            {"payload", payload}
        }}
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
