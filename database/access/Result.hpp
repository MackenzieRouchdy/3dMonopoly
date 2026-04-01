#pragma once

#include <string>

struct Result {
    int id;
    int game_id;
    int user_id;
    int rank;
    int final_amount;
    std::string created_at;
};