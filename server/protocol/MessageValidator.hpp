#pragma once

#include "Message.hpp"

class MessageValidator {
public:
    static bool validate(const Message& msg);
};
