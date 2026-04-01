#ifndef USER_STATS_REPOSITORY_HPP
#define USER_STATS_REPOSITORY_HPP

#include "UserStats.hpp"
#include <optional>

class UserStatsRepository {
public:
    static bool createUserStats(int userId);

    static std::optional<UserStats> findByUserId(int userId);

    static bool updateGamesPlayed(int userId, int gamesPlayed);
    static bool updateGamesWon(int userId, int gamesWon);
    static bool updateLevel(int userId, int level);
    static bool updateLastGameNow(int userId);

    static bool incrementGamesPlayed(int userId);
    static bool incrementGamesWon(int userId);

    static bool exists(int userId);
    static bool deleteByUserId(int userId);
};

#endif