#pragma once

#include <optional>
#include <string>

struct UserStats {
    int user_id;
    int games_played;
    int games_won;
    int level;
    std::optional<std::string> last_game;
};