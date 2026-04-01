#include "DatabaseManager.hpp"

#include <stdexcept>
#include <iostream>

// =========================================================
// Helpers
// =========================================================

static User buildUserFromRow(const pqxx::row& row) {
    User user;
    user.id = row["id"].as<int>();
    user.user_name = row["user_name"].as<std::string>();
    user.password_hash = row["password_hash"].as<std::string>();
    user.created_at = row["created_at"].as<std::string>();

    if (row["last_login"].is_null()) {
        user.last_login = std::nullopt;
    } else {
        user.last_login = row["last_login"].as<std::string>();
    }

    return user;
}

static Game buildGameFromRow(const pqxx::row& row) {
    Game game;
    game.id = row["id"].as<int>();
    game.creator_id = row["creator_id"].as<int>();
    game.code = row["code"].as<std::string>();
    game.status = fromString(row["status"].as<std::string>());
    game.created_at = row["created_at"].as<std::string>();

    if (row["ended_at"].is_null()) {
        game.ended_at = std::nullopt;
    } else {
        game.ended_at = row["ended_at"].as<std::string>();
    }

    return game;
}

static Result buildResultFromRow(const pqxx::row& row) {
    Result result;
    result.id = row["id"].as<int>();
    result.game_id = row["game_id"].as<int>();
    result.user_id = row["user_id"].as<int>();
    result.rank = row["rank"].as<int>();
    result.final_amount = row["final_amount"].as<int>();
    result.created_at = row["created_at"].as<std::string>();
    return result;
}

static UserStats buildUserStatsFromRow(const pqxx::row& row) {
    UserStats stats;
    stats.user_id = row["user_id"].as<int>();
    stats.games_played = row["games_played"].as<int>();
    stats.games_won = row["games_won"].as<int>();
    stats.level = row["level"].as<int>();

    if (row["last_game"].is_null()) {
        stats.last_game = std::nullopt;
    } else {
        stats.last_game = row["last_game"].as<std::string>();
    }

    return stats;
}

// =========================================================
// Connexion
// =========================================================

pqxx::connection& DatabaseManager::getConnection() {
    static pqxx::connection conn(
        "dbname=monopoly3d "
        "user=monopoly "
        "password=monopoly_l3S6 "
        "host=db "
        "port=5432"
    );

    if (!conn.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir la connexion PostgreSQL.");
    }

    return conn;
}

// =========================================================
// USER
// =========================================================

std::optional<User> DatabaseManager::findUserById(int id) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT id, user_name, password_hash, created_at, last_login "
            "FROM app_user WHERE id = $1",
            id
        );

        if (result.empty()) return std::nullopt;
        return buildUserFromRow(result[0]);

    } catch (const std::exception& e) {
        std::cerr << "[findUserById] " << e.what() << std::endl;
        return std::nullopt;
    }
}

std::optional<User> DatabaseManager::findUserByUsername(const std::string& username) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT id, user_name, password_hash, created_at, last_login "
            "FROM app_user WHERE user_name = $1",
            username
        );

        if (result.empty()) return std::nullopt;
        return buildUserFromRow(result[0]);

    } catch (const std::exception& e) {
        std::cerr << "[findUserByUsername] " << e.what() << std::endl;
        return std::nullopt;
    }
}

std::optional<User> DatabaseManager::login(const std::string& username,
                                           const std::string& passwordHash) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT id, user_name, password_hash, created_at, last_login "
            "FROM app_user WHERE user_name = $1 AND password_hash = $2",
            username, passwordHash
        );

        if (result.empty()) return std::nullopt;
        return buildUserFromRow(result[0]);

    } catch (const std::exception& e) {
        std::cerr << "[login] " << e.what() << std::endl;
        return std::nullopt;
    }
}

bool DatabaseManager::createUser(const std::string& username,
                                 const std::string& passwordHash) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "INSERT INTO app_user (user_name, password_hash) "
            "VALUES ($1, $2) "
            "ON CONFLICT (user_name) DO NOTHING "
            "RETURNING id",
            username, passwordHash
        );

        tx.commit();
        return !result.empty();

    } catch (const std::exception& e) {
        std::cerr << "[createUser] " << e.what() << std::endl;
        return false;
    }
}

int DatabaseManager::createUserAndReturnId(const std::string& username,
                                           const std::string& passwordHash) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "INSERT INTO app_user (user_name, password_hash) "
            "VALUES ($1, $2) "
            "ON CONFLICT (user_name) DO NOTHING "
            "RETURNING id",
            username, passwordHash
        );

        tx.commit();
        if (result.empty()) return -1;
        return result[0]["id"].as<int>();

    } catch (const std::exception& e) {
        std::cerr << "[createUserAndReturnId] " << e.what() << std::endl;
        return -1;
    }
}

bool DatabaseManager::updateLastLogin(int userId) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "UPDATE app_user SET last_login = NOW() WHERE id = $1",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[updateLastLogin] " << e.what() << std::endl;
        return false;
    }
}

// =========================================================
// GAME
// =========================================================

int DatabaseManager::createGame(int creatorId, const std::string& code,
                                GameStatus status) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "INSERT INTO game (creator_id, code, status) "
            "VALUES ($1, $2, $3) RETURNING id",
            creatorId, code, toString(status)
        );

        tx.commit();
        if (result.empty()) return -1;
        return result[0]["id"].as<int>();

    } catch (const std::exception& e) {
        std::cerr << "[createGame] " << e.what() << std::endl;
        return -1;
    }
}

std::optional<Game> DatabaseManager::findGameById(int gameId) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT id, creator_id, code, status, created_at, ended_at "
            "FROM game WHERE id = $1",
            gameId
        );

        if (result.empty()) return std::nullopt;
        return buildGameFromRow(result[0]);

    } catch (const std::exception& e) {
        std::cerr << "[findGameById] " << e.what() << std::endl;
        return std::nullopt;
    }
}

std::optional<Game> DatabaseManager::findGameByCode(const std::string& code) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT id, creator_id, code, status, created_at, ended_at "
            "FROM game WHERE code = $1",
            code
        );

        if (result.empty()) return std::nullopt;
        return buildGameFromRow(result[0]);

    } catch (const std::exception& e) {
        std::cerr << "[findGameByCode] " << e.what() << std::endl;
        return std::nullopt;
    }
}

std::vector<Game> DatabaseManager::findGamesByStatus(GameStatus status) {
    std::vector<Game> games;

    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT id, creator_id, code, status, created_at, ended_at "
            "FROM game WHERE status = $1 ORDER BY created_at DESC",
            toString(status)
        );

        for (const auto& row : result) {
            games.push_back(buildGameFromRow(row));
        }

    } catch (const std::exception& e) {
        std::cerr << "[findGamesByStatus] " << e.what() << std::endl;
    }

    return games;
}

std::vector<Game> DatabaseManager::findGamesByCreatorId(int creatorId) {
    std::vector<Game> games;

    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT id, creator_id, code, status, created_at, ended_at "
            "FROM game WHERE creator_id = $1 ORDER BY created_at DESC",
            creatorId
        );

        for (const auto& row : result) {
            games.push_back(buildGameFromRow(row));
        }

    } catch (const std::exception& e) {
        std::cerr << "[findGamesByCreatorId] " << e.what() << std::endl;
    }

    return games;
}

bool DatabaseManager::updateGameStatus(int gameId, GameStatus newStatus) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "UPDATE game SET status = $1 WHERE id = $2",
            toString(newStatus), gameId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[updateGameStatus] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::setGameEndedAtNow(int gameId) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "UPDATE game SET ended_at = NOW() WHERE id = $1",
            gameId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[setGameEndedAtNow] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::gameExists(int gameId) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT 1 FROM game WHERE id = $1",
            gameId
        );

        return !result.empty();

    } catch (const std::exception& e) {
        std::cerr << "[gameExists] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::isGameJoinable(int gameId) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT 1 FROM game WHERE id = $1 AND status = $2",
            gameId, toString(GameStatus::IN_LOBBY)
        );

        return !result.empty();

    } catch (const std::exception& e) {
        std::cerr << "[isGameJoinable] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::deleteGame(int gameId) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "DELETE FROM game WHERE id = $1",
            gameId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[deleteGame] " << e.what() << std::endl;
        return false;
    }
}

// =========================================================
// RESULT
// =========================================================

int DatabaseManager::createResult(int gameId, int userId, int rank, int finalAmount) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "INSERT INTO result (game_id, user_id, rank, final_amount) "
            "VALUES ($1, $2, $3, $4) "
            "RETURNING id",
            gameId, userId, rank, finalAmount
        );

        tx.commit();
        if (result.empty()) return -1;
        return result[0]["id"].as<int>();

    } catch (const std::exception& e) {
        std::cerr << "[createResult] " << e.what() << std::endl;
        return -1;
    }
}

std::optional<Result> DatabaseManager::findResultById(int resultId) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT id, game_id, user_id, rank, final_amount, created_at "
            "FROM result WHERE id = $1",
            resultId
        );

        if (result.empty()) return std::nullopt;
        return buildResultFromRow(result[0]);

    } catch (const std::exception& e) {
        std::cerr << "[findResultById] " << e.what() << std::endl;
        return std::nullopt;
    }
}

std::vector<Result> DatabaseManager::findResultsByGameId(int gameId) {
    std::vector<Result> results;

    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT id, game_id, user_id, rank, final_amount, created_at "
            "FROM result WHERE game_id = $1 ORDER BY rank ASC",
            gameId
        );

        for (const auto& row : result) {
            results.push_back(buildResultFromRow(row));
        }

    } catch (const std::exception& e) {
        std::cerr << "[findResultsByGameId] " << e.what() << std::endl;
    }

    return results;
}

std::vector<Result> DatabaseManager::findResultsByUserId(int userId) {
    std::vector<Result> results;

    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT id, game_id, user_id, rank, final_amount, created_at "
            "FROM result WHERE user_id = $1 ORDER BY created_at DESC",
            userId
        );

        for (const auto& row : result) {
            results.push_back(buildResultFromRow(row));
        }

    } catch (const std::exception& e) {
        std::cerr << "[findResultsByUserId] " << e.what() << std::endl;
    }

    return results;
}

bool DatabaseManager::resultExists(int resultId) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT 1 FROM result WHERE id = $1",
            resultId
        );

        return !result.empty();

    } catch (const std::exception& e) {
        std::cerr << "[resultExists] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::deleteResult(int resultId) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "DELETE FROM result WHERE id = $1",
            resultId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[deleteResult] " << e.what() << std::endl;
        return false;
    }
}

// =========================================================
// USER_STATS
// =========================================================

bool DatabaseManager::createUserStats(int userId) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "INSERT INTO user_stats (user_id, games_played, games_won, level) "
            "VALUES ($1, 0, 0, 1) "
            "ON CONFLICT (user_id) DO NOTHING",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[createUserStats] " << e.what() << std::endl;
        return false;
    }
}

std::optional<UserStats> DatabaseManager::findUserStatsByUserId(int userId) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT user_id, games_played, games_won, level, last_game "
            "FROM user_stats WHERE user_id = $1",
            userId
        );

        if (result.empty()) return std::nullopt;
        return buildUserStatsFromRow(result[0]);

    } catch (const std::exception& e) {
        std::cerr << "[findUserStatsByUserId] " << e.what() << std::endl;
        return std::nullopt;
    }
}

bool DatabaseManager::updateGamesPlayed(int userId, int gamesPlayed) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "UPDATE user_stats SET games_played = $1 WHERE user_id = $2",
            gamesPlayed, userId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[updateGamesPlayed] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::updateGamesWon(int userId, int gamesWon) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "UPDATE user_stats SET games_won = $1 WHERE user_id = $2",
            gamesWon, userId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[updateGamesWon] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::updateLevel(int userId, int level) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "UPDATE user_stats SET level = $1 WHERE user_id = $2",
            level, userId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[updateLevel] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::updateLastGameNow(int userId) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "UPDATE user_stats SET last_game = NOW() WHERE user_id = $1",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[updateLastGameNow] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::incrementGamesPlayed(int userId) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "UPDATE user_stats "
            "SET games_played = games_played + 1 "
            "WHERE user_id = $1",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[incrementGamesPlayed] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::incrementGamesWon(int userId) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "UPDATE user_stats "
            "SET games_won = games_won + 1 "
            "WHERE user_id = $1",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[incrementGamesWon] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::userStatsExists(int userId) {
    try {
        pqxx::read_transaction tx(getConnection());

        auto result = tx.exec_params(
            "SELECT 1 FROM user_stats WHERE user_id = $1",
            userId
        );

        return !result.empty();

    } catch (const std::exception& e) {
        std::cerr << "[userStatsExists] " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::deleteUserStatsByUserId(int userId) {
    try {
        pqxx::work tx(getConnection());

        auto result = tx.exec_params(
            "DELETE FROM user_stats WHERE user_id = $1",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (const std::exception& e) {
        std::cerr << "[deleteUserStatsByUserId] " << e.what() << std::endl;
        return false;
    }
}