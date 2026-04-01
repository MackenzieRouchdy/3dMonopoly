#include "ResultRepository.hpp"
#include "Database.hpp"

#include <pqxx/pqxx>
#include <iostream>

static Result buildResultFromRow(const pqxx::row& row) {
    Result result;
    result.id = row["id"].as<int>();
    result.game_id = row["game_id"].as<int>();
    result.user_id = row["user_id"].as<int>();
    result.rank = row["rank"].as<int>();
    result.final_amount = row["final_amount"].as<int>();
    result.created_at = row["created_at"].c_str();
    return result;
}

int ResultRepository::createResult(int gameId, int userId, int rank, int finalAmount) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "INSERT INTO result (game_id, user_id, rank, final_amount) "
            "VALUES ($1, $2, $3, $4) "
            "RETURNING id",
            gameId,
            userId,
            rank,
            finalAmount
        );

        tx.commit();

        if (!result.empty()) {
            return result[0]["id"].as<int>();
        }

        return -1;
    } catch (const std::exception& e) {
        std::cerr << "[ResultRepository::createResult] Erreur: "
                  << e.what() << std::endl;
        return -1;
    }
}

std::optional<Result> ResultRepository::findById(int resultId) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "SELECT id, game_id, user_id, rank, final_amount, created_at "
            "FROM result "
            "WHERE id = $1",
            resultId
        );

        if (result.empty()) {
            return std::nullopt;
        }

        return buildResultFromRow(result[0]);
    } catch (const std::exception& e) {
        std::cerr << "[ResultRepository::findById] Erreur: "
                  << e.what() << std::endl;
        return std::nullopt;
    }
}

std::vector<Result> ResultRepository::findByGameId(int gameId) {
    std::vector<Result> results;

    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "SELECT id, game_id, user_id, rank, final_amount, created_at "
            "FROM result "
            "WHERE game_id = $1 "
            "ORDER BY rank ASC",
            gameId
        );

        for (const auto& row : result) {
            results.push_back(buildResultFromRow(row));
        }
    } catch (const std::exception& e) {
        std::cerr << "[ResultRepository::findByGameId] Erreur: "
                  << e.what() << std::endl;
    }

    return results;
}

std::vector<Result> ResultRepository::findByUserId(int userId) {
    std::vector<Result> results;

    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "SELECT id, game_id, user_id, rank, final_amount, created_at "
            "FROM result "
            "WHERE user_id = $1 "
            "ORDER BY created_at DESC",
            userId
        );

        for (const auto& row : result) {
            results.push_back(buildResultFromRow(row));
        }
    } catch (const std::exception& e) {
        std::cerr << "[ResultRepository::findByUserId] Erreur: "
                  << e.what() << std::endl;
    }

    return results;
}

bool ResultRepository::exists(int resultId) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "SELECT 1 FROM result WHERE id = $1",
            resultId
        );

        return !result.empty();
    } catch (const std::exception& e) {
        std::cerr << "[ResultRepository::exists] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}

bool ResultRepository::deleteResult(int resultId) {
    try {
        pqxx::work tx(Database::getConnection());

        pqxx::result result = tx.exec_params(
            "DELETE FROM result WHERE id = $1",
            resultId
        );

        tx.commit();

        return result.affected_rows() > 0;
    } catch (const std::exception& e) {
        std::cerr << "[ResultRepository::deleteResult] Erreur: "
                  << e.what() << std::endl;
        return false;
    }
}