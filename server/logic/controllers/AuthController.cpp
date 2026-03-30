#include "AuthController.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include "DatabaseManager.hpp"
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
    std::string username = msg.data["username"];
    std::string password = msg.data["password"];
    
    std::optional<User> loggedInUser = DatabaseManager::login(username, password);
    
    json data;
    std::vector<int> recipients = { msg.data["clientID"] };

    if (loggedInUser.has_value()) {
        data["clientID"] = msg.data["clientID"];
        
        json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, false, data);
        obs.update(response, recipients);
    } else {
        data["codeErreur"] = AUTH_INVALID;
        data["messageErreur"] = "Incorrect username or password.";
        json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, true, data);
        obs.update(response, recipients);
    }
}

void AuthController::registerUser(const Message& msg) {
    std::string username = msg.data["username"];
    std::string password = msg.data["password"];

    bool success = DatabaseManager::createUser(username, password);

    json data;
    std::vector<int> recipients = { msg.data["clientID"] };

    if (success) {
        data["clientID"] = msg.data["clientID"];

        json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, false, data);
        obs.update(response, recipients);
        
    } else {
        data["codeErreur"] = USERNAME_TAKEN;
        data["messageErreur"] = "Registration failed: this username is already taken.";
        
        json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, true, data);
        
        obs.update(response, recipients);
    }
}
