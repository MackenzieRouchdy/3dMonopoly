#include "AuthController.hpp"
#include "CmdLogin.hpp"
#include "CmdLogout.hpp"
#include "CmdRegister.hpp"
#include <iostream>

AuthController::AuthController(std::vector<IObserver *> obs) : IController(obs) {
    handlers.resize(3, nullptr);

    handlers[Codes::SubID::Auth::LOGIN] = &Monopoly::Auth::CmdLogin::run;
    handlers[Codes::SubID::Auth::LOGOUT] = &Monopoly::Auth::CmdLogout::run;
    handlers[Codes::SubID::Auth::REGISTER] = &Monopoly::Auth::CmdRegister::run;
}

void AuthController::handler(const Message &msg) {
    std::cout << "[AuthController] Handling message SubID: " << msg.subID
            << " from Client: " << msg.clientID << std::endl;
    if (msg.subID < 0 || 3 < msg.subID) {
        std::cerr << "[AuthController] Error: SubID hors limites (" << msg.subID
                    << ")\n";
        return;
    }

    commandFunc func = handlers[msg.subID];
    if (func == nullptr) {
        std::cerr << "[AuthController] Error: no handler for subID " << msg.subID
                    << "\n";    
        return;
    }

    std::cout << "[AuthController] Command execution OK for SubID: " << msg.subID
            << std::endl;
    func(nullptr, msg, obs);
}
