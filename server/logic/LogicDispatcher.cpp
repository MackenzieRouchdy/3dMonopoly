#include "LogicDispatcher.hpp"

#include "MessageValidator.hpp"
#include "Code.hpp"
#include "json.hpp"
#include "ResponseBuilder.hpp"
#include <vector>

LogicDispatcher::LogicDispatcher
    (ThreadSafeQueue& q, IObserver& obs) 
    : queue(q), networkObserver(obs),
    game(obs), lobby(obs), auth(obs) {}

LogicDispatcher::run() {
    Message& msg, msgError;
    json data;
    json response;
    while (true) {
        Message msg = queue.pop();

        if (!MessageValidator::validate(msg)) { // Error
            json datat;
            data["codeErreur"] = BAD_JSON
            data["messageErreur"] = "The sent JSON format is invalid or corrupted."
            
            json response = ResponseBuilder::buildResponse(msg.mainID, msg.subID, true, datat);
            
            std::vector<int> recipient = { clientID };

            networkObserver.update(response, recipient);
        } else {
            dispatch(msg);
        }
    }
}

LogicDispatcher::dispatch(msg : Message) {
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

    default: // Error
        data["codeErreur"] = UNKNOWN_MESSAGE
        data["messageErreur"] = "The MainID is not recognized by the server."

        response = ResponseBuilder::buildResponse(msg.mainID, msg.subID, true, datat);
            
        std::vector<int> recipient = { clientID };

        networkObserver.update(response, recipient);
    }
}
