#include "AuthController.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
// #include "DatabaseManager.hpp"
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
    // pass
}

void AuthController::registerUser(const Message& msg) {
    // pass
}
