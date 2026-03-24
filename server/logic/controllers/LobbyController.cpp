#include "LobbyController.hpp"
#include "MessageBuilder.hpp"
#include <vector>

LobbyController::LobbyController(IObserver& obs) : IController(obs) {}

void LobbyController::handler(const Message& msg) {
    switch (msg.subID) {
    default:
        break;
    }
}
