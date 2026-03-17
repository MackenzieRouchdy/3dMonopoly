#pragma once

#include "IController.hpp"

class AuthController : public IController {
private:

public:
    void handler(Message msg) {
        switch (msg.subID) {
        case LOGIN:
            break;
        case LOGOUT:
            break;
        case REGISTER:
            break;
        default:
        }
    }
};
