#pragma once

#include <pqxx/pqxx>
#include <optional>
#include <string>
#include "models/User.hpp"

/*
 * =========================================================
 * Classe : DatabaseManager
 * Description :
 *  Centralise :
 *   - la connexion PostgreSQL
 *   - toutes les opérations liées aux utilisateurs
 * =========================================================
 */
class DatabaseManager {
public:
    // =========================
    // Connexion
    // =========================
    static pqxx::connection& getConnection();

    // =========================
    // User
    // =========================
    static std::optional<User> findUserById(int id);

    static std::optional<User> findUserByUsername(const std::string& username);

    static std::optional<User> login(const std::string& username,
                                     const std::string& passwordHash);

    static bool createUser(const std::string& username,
                           const std::string& passwordHash);

    static int createUserAndReturnId(const std::string& username,
                                     const std::string& passwordHash);

    static bool updateLastLogin(int userId);

private:
    DatabaseManager() = default;
};