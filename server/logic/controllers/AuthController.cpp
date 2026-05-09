#include "AuthController.hpp"
#include "DatabaseManager.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"

AuthController::AuthController(std::vector<IObserver*> obs) : IController(obs) {}

void AuthController::handler(const Message& msg) {
    std::cout << "[AuthController] Handling message SubID: " << msg.subID << " from Client: " << msg.clientID << std::endl;
    switch (msg.subID) {
    case Codes::SubID::Auth::LOGIN:
        this->login(msg);
        break;

    case Codes::SubID::Auth::LOGOUT:
        std::cout << "[AuthController] Logout requested for Client: " << msg.clientID << std::endl;
        break;

    case Codes::SubID::Auth::REGISTER:
        this->registerUser(msg);
        break;

    default:
        std::cerr << "[AuthController] Error: Unknown SubID " << msg.subID << std::endl;
        break;
    }
}

void AuthController::login(const Message& msg) {
    std::vector<int> recipients = { msg.clientID };
    
    std::hash<std::string> h;
    std::optional<User> loggedInUser = DatabaseManager::login(msg.data["username"], std::to_string(h(msg.data["password"])));

    if (loggedInUser.has_value()) {
        std::cout << "[AuthController] Login SUCCESS for user: " << msg.data["username"] << std::endl;
        json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, {});
        for (IObserver* o : obs) {
            o->update(response, recipients);
        }

    } else {
        std::cerr << "[AuthController] Login FAILED for user: " << msg.data["username"] << std::endl;
        json response = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::AUTH_INVALID);
        for (IObserver* o : obs) {
            o->update(response, recipients);
        }
    }
}

void AuthController::registerUser(const Message& msg) {
    std::vector<int> recipients = { msg.clientID };

    std::hash<std::string> h;
    bool success = DatabaseManager::createUser(msg.data["username"], std::to_string(h(msg.data["password"])));

    if (success) {
        std::cout << "[AuthController] Registration SUCCESS for user: " << msg.data["username"] << std::endl;
        json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, {});
        for (IObserver* o : obs) {
            o->update(response, recipients);
        }
        
    } else {
        std::cerr << "[AuthController] Registration FAILED for user: " << msg.data["username"] << " (Username taken?)" << std::endl;
        json response = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::USERNAME_TAKEN);
        for (IObserver* o : obs) {
            o->update(response, recipients);
        }
    }
}
