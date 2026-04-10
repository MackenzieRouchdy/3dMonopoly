#include "MessageBuilder.hpp"
#include "Code.hpp"

json MessageBuilder::buildResponse(int mainID, int subID, const json& data) {
    json safeData = (data.is_null() || data.empty()) ? json::object() : data;

    return {
        {"mainID", mainID},
        {"subID",  subID},
        {"erreur", false},
        {"data",   safeData}
    };
}

json MessageBuilder::buildServerPush(int eventType, const json& payload) {
    json safePayload = (payload.is_null() || payload.empty()) ? json::object() : payload;

    return {
        {"mainID", SERVER_PUSH},
        {"subID",  EVENT_TYPE},
        {"erreur", false},
        {"data",   {
            {"eventType", eventType},
            {"payload", safePayload}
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
