#include "LogicDispatcher.hpp"

#include "MessageValidator.hpp"
#include "Code.hpp"
#include "json.hpp"
#include "MessageBuilder.hpp"
#include <vector>

LogicDispatcher::LogicDispatcher
    (ThreadSafeQueue& q, IObserver& obs) 
    : queue(q), networkObserver(obs),
    game(obs), lobby(obs), auth(obs) {}

void LogicDispatcher::run() {
    while (true) {
        Message msg = queue.pop();

        if (!MessageValidator::validate(msg.data)) {
            json data;
            data["codeErreur"] = BAD_JSON;
            data["messageErreur"] = "The sent JSON format is invalid or corrupted.";
            
            json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, true, data);
            
            std::vector<int> recipients = { msg.data["clientID"] };

            networkObserver.update(response, recipients);
        } else
            dispatch(msg);
    }
}

void LogicDispatcher::dispatch(Message msg) {
    json data;
    json response;
    std::vector<int> recipients;

    switch (msg.mainID) {
    case AUTHENTIFICATION:
        auth.handler(msg);
        break;

    case LOBBY:
        lobby.handler(msg);
        break;

    case GAME:
        game.handler(msg);
        break;

    default:
        data["codeErreur"] = UNKNOWN_MESSAGE;
        data["messageErreur"] = "The MainID is not recognized by the server.";
        
        response = MessageBuilder::buildResponse(msg.mainID, msg.subID, true, data);
        
        recipients = { msg.data["clientID"] };

        networkObserver.update(response, recipients);
    }
}
