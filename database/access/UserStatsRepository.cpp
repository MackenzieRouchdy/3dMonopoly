#include "UserStatsRepository.hpp"
#include "Database.hpp"

#include <pqxx/pqxx>
#include <iostream>

static UserStats buildUserStatsFromRow(const pqxx::row& row) {
    UserStats stats;
    stats.user_id = row["user_id"].as<int>();
    stats.games_played = row["games_played"].as<int>();
    stats.games_won = row["games_won"].as<int>();
    stats.level = row["level"].as<int>();

    if (row["last_game"].is_null()) {
        stats.last_game = std::nullopt;
    } else {
        stats.last_game = row["last_game"].c_str();
    }

    return stats;
}

bool UserStatsRepository::createUserStats(int userId) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "INSERT INTO user_stats (user_id, games_played, games_won, level) "
            "VALUES ($1, 0, 0, 1) "
            "ON CONFLICT (user_id) DO NOTHING",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;
    } catch (const std::exception& e) {
        std::cerr << "[UserStatsRepository::createUserStats] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}

std::optional<UserStats> UserStatsRepository::findByUserId(int userId) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "SELECT user_id, games_played, games_won, level, last_game "
            "FROM user_stats "
            "WHERE user_id = $1",
            userId
        );

        if (result.empty()) {
            return std::nullopt;
        }

        return buildUserStatsFromRow(result[0]);
    } catch (const std::exception& e) {
        std::cerr << "[UserStatsRepository::findByUserId] Erreur: "
                  << e.what() << std::endl;
        return std::nullopt;
    }
}

bool UserStatsRepository::updateGamesPlayed(int userId, int gamesPlayed) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "UPDATE user_stats "
            "SET games_played = $1 "
            "WHERE user_id = $2",
            gamesPlayed,
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;
    } catch (const std::exception& e) {
        std::cerr << "[UserStatsRepository::updateGamesPlayed] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}

bool UserStatsRepository::updateGamesWon(int userId, int gamesWon) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "UPDATE user_stats "
            "SET games_won = $1 "
            "WHERE user_id = $2",
            gamesWon,
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;
    } catch (const std::exception& e) {
        std::cerr << "[UserStatsRepository::updateGamesWon] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}

bool UserStatsRepository::updateLevel(int userId, int level) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "UPDATE user_stats "
            "SET level = $1 "
            "WHERE user_id = $2",
            level,
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;
    } catch (const std::exception& e) {
        std::cerr << "[UserStatsRepository::updateLevel] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}

bool UserStatsRepository::updateLastGameNow(int userId) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "UPDATE user_stats "
            "SET last_game = NOW() "
            "WHERE user_id = $1",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;
    } catch (const std::exception& e) {
        std::cerr << "[UserStatsRepository::updateLastGameNow] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}

bool UserStatsRepository::incrementGamesPlayed(int userId) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "UPDATE user_stats "
            "SET games_played = games_played + 1 "
            "WHERE user_id = $1",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;
    } catch (const std::exception& e) {
        std::cerr << "[UserStatsRepository::incrementGamesPlayed] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}

bool UserStatsRepository::incrementGamesWon(int userId) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "UPDATE user_stats "
            "SET games_won = games_won + 1 "
            "WHERE user_id = $1",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;
    } catch (const std::exception& e) {
        std::cerr << "[UserStatsRepository::incrementGamesWon] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}

bool UserStatsRepository::exists(int userId) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "SELECT 1 FROM user_stats WHERE user_id = $1",
            userId
        );

        return !result.empty();
    } catch (const std::exception& e) {
        std::cerr << "[UserStatsRepository::exists] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}

bool UserStatsRepository::deleteByUserId(int userId) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "DELETE FROM user_stats WHERE user_id = $1",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;
    } catch (const std::exception& e) {
        std::cerr << "[UserStatsRepository::deleteByUserId] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}