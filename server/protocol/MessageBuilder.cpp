#include "MessageBuilder.hpp"

json MessageBuild::buildResponse(int mainID, int subID, bool erreur, const json& data) {
    json response;
    response["mainID"] = mainID;
    response["subID"] = subID;
    response["erreur"] = erreur;
    response["data"] = data;
    
    return response;
}

json MessageBuild::buildSnapshot(int mainID, int subID, bool erreur, const json& data) {
    json response;
    response["mainID"] = mainID;
    response["subID"] = subID;
    response["erreur"] = erreur;
    response["data"] = data;
    
    return response;
}

json MessageBuild::buildEvent(int mainID, int subID, bool erreur, const json& data) {
    json response;
    response["mainID"] = mainID;
    response["subID"] = subID;
    response["erreur"] = erreur;
    response["data"] = data;
    
    return response;
}
