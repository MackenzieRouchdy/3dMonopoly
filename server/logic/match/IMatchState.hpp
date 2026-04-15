#pragma once
#include "Code.hpp"
#include <optional>

struct returnExecute {
        bool ok;
        Codes::ErrorCode error;

        static returnExecute success() {
            return {true, Codes::ErrorCode::NO_ERROR};
        }

        static returnExecute failure(Codes::ErrorCode error) {
            return {false, error};
        }
    };

class IMatchState {
private:

public:
    virtual returnExecute canExecute(int mainID, int subID) = 0;
    virtual ~IMatchState() = default;
};
