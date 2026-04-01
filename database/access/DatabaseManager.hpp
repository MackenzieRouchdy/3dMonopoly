#pragma once

#include <pqxx/pqxx>
#include <optional>
#include <vector>
#include <string>

#include "User.hpp"
#include "Game.hpp"
#include "Result.hpp"
#include "UserStats.hpp"

class DatabaseManager {
public:
    static pqxx::connection& getConnection();

    // USER
    static std::optional<User> findUserById(int id);
    static std::optional<User> findUserByUsername(const std::string& username);
    static std::optional<User> login(const std::string& username,
                                     const std::string& passwordHash);
    static bool createUser(const std::string& username,
                           const std::string& passwordHash);
    static int createUserAndReturnId(const std::string& username,
                                     const std::string& passwordHash);
    static bool updateLastLogin(int userId);

    // GAME
    static int createGame(int creatorId, const std::string& code,
                          GameStatus status = GameStatus::IN_LOBBY);
    static std::optional<Game> findGameById(int gameId);
    static std::optional<Game> findGameByCode(const std::string& code);
    static std::vector<Game> findGamesByStatus(GameStatus status);
    static std::vector<Game> findGamesByCreatorId(int creatorId);
    static bool updateGameStatus(int gameId, GameStatus newStatus);
    static bool setGameEndedAtNow(int gameId);
    static bool gameExists(int gameId);
    static bool isGameJoinable(int gameId);
    static bool deleteGame(int gameId);

    // RESULT
    static int createResult(int gameId, int userId, int rank, int finalAmount);
    static std::optional<Result> findResultById(int resultId);
    static std::vector<Result> findResultsByGameId(int gameId);
    static std::vector<Result> findResultsByUserId(int userId);
    static bool resultExists(int resultId);
    static bool deleteResult(int resultId);

    // USER_STATS
    static bool createUserStats(int userId);
    static std::optional<UserStats> findUserStatsByUserId(int userId);
    static bool updateGamesPlayed(int userId, int gamesPlayed);
    static bool updateGamesWon(int userId, int gamesWon);
    static bool updateLevel(int userId, int level);
    static bool updateLastGameNow(int userId);
    static bool incrementGamesPlayed(int userId);
    static bool incrementGamesWon(int userId);
    static bool userStatsExists(int userId);
    static bool deleteUserStatsByUserId(int userId);

private:
    DatabaseManager() = default;
};