#include "GameController.hpp"
#include "MessageBuilder.hpp"
#include <vector>

GameController::GameController(IObserver& obs) : IController(obs) {}

void GameController::handler(const Message& msg) {
    switch (msg.subID) {
    default:
        break;
    }
}
