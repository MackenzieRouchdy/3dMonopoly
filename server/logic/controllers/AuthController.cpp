#include "AuthController.hpp"
#include "DatabaseManager.hpp"
#include "MessageBuilder.hpp"
#include "SessionManager.hpp"
#include "Code.hpp"

//AuthController::AuthController(std::vector<IObserver*> obs) : IController(obs) {}

AuthController::AuthController(
    std::vector<IObserver*> obs,
    MatchManager& matchManager
)
: IController(obs),        
  matchManager(matchManager)
{}

void AuthController::handler(const Message& msg) {
    switch (msg.subID) {
    case Codes::SubID::Auth::LOGIN:
        this->login(msg);
        break;

    case Codes::SubID::Auth::LOGOUT:
        break;

    case Codes::SubID::Auth::REGISTER:
        this->registerUser(msg);
        break;

    default:
        break;
    }
}

void AuthController::login(const Message& msg) {
    std::vector<int> recipients = { msg.clientID };

    std::hash<std::string> h;
    std::optional<User> loggedInUser =
        DatabaseManager::login(
            msg.data["username"],
            std::to_string(h(msg.data["password"]))
        );

    if (!loggedInUser.has_value()) {
        json response = MessageBuilder::buildError(
            msg.mainID,
            msg.subID,
            Codes::ErrorCode::AUTH_INVALID
        );
        
        for (IObserver* o : obs) {
            o->update(response, recipients);
        }

        return;
    }

    User user = loggedInUser.value();
    SessionManager::getInstance()->setUserID(msg.clientID, user.id);

    json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, {});
    for (IObserver* o : obs) {
        o->update(response, recipients);
    }

    Match* match = matchManager.findActiveMatchByUserID(user.id);

    if (match != nullptr) {
        matchManager.reconnectClient(user.id, msg.clientID);

        json snapshot = MessageBuilder::buildResponse(
            Codes::MainID::SERVER_PUSH,
            1,
            {
                {"state", match->getGameState().toJSON()}
            }
        );

        for (IObserver* o : obs) {
            o->update(snapshot, recipients);
        }

        json push = MessageBuilder::buildServerPush(
            Codes::EventType::PLAYER_RECONNECTED,
            {
                {"clientID", msg.clientID}
            }
        );

        for (IObserver* o : obs) {
            o->update(push, match->getAllClientID());
        }
    }
}

void AuthController::registerUser(const Message& msg) {
    std::vector<int> recipients = { msg.clientID };

    std::hash<std::string> h;
    bool success = DatabaseManager::createUser(msg.data["username"], std::to_string(h(msg.data["password"])));

    if (success) {
        json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, {});
        for (IObserver* o : obs) {
            o->update(response, recipients);
        }
        
    } else {
        json response = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::USERNAME_TAKEN);
        for (IObserver* o : obs) {
            o->update(response, recipients);
        }
    }
}
