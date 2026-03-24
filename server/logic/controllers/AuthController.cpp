#include "AuthController.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include "UserService.hpp"
#include <vector>

AuthController::AuthController(IObserver& obs) : IController(obs) {}

void AuthController::handler(const Message& msg) {
    switch (msg.subID) {
    case LOGIN:
        this->login(msg);
        break;

    case LOGOUT:
        break;

    case REGISTER:
        this->registerUser(msg);
        break;

    default:
        break;
    }
}

void AuthController::login(const Message& msg) {
std::string username = msg.payload["username"];
    std::string password = msg.payload["password"];
    
    std::optional<User> loggedInUser = UserService::login(username, password);
    
    json data;
    std::vector<int> recipients = { msg.clientID };

    if (loggedInUser.has_value()) {
        data["clientID"] = msg.clientID;
        
        json response = ResponseBuilder::buildResponse(1, 1, false, data);
        obs.update(response, recipients);
    } else {
        data["codeErreur"] = AUTH_INVALID;
        data["messageErreur"] = "Incorrect username or password.";
        json response = ResponseBuilder::buildResponse(1, 1, true, data);
        obs.update(response, recipients);
    }
}

void AuthController::registerUser(const Message& msg) {
    std::string username = msg.payload["username"];
    std::string password = msg.payload["password"];

    bool success = UserService::registerUser(username, password);

    json data;
    std::vector<int> recipients = { msg.clientID };

    if (success) {
        data["clientID"] = msg.clientID;

        json response = ResponseBuilder::buildResponse(msg.mainID, msg.subID, false, data);
        obs.update(response, recipients);
        
    } else {
        data["codeErreur"] = USERNAME_TAKEN;
        data["messageErreur"] = "Registration failed: this username is already taken.";
        
        json response = ResponseBuilder::buildResponse(msg.mainID, msg.subID, true, data);
        
        obs.update(response, recipients);
    }
}
