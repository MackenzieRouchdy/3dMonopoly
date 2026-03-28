#include "DatabaseManager.hpp"
#include <stdexcept>
#include <iostream>

// =========================
// Connexion
// =========================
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

// =========================
// User
// =========================
std::optional<User> DatabaseManager::findUserById(int id) {
    try {
        pqxx::work tx(getConnection());

        pqxx::result result = tx.exec_params(
            "SELECT id, user_name, password_hash, created_at, last_login "
            "FROM app_user WHERE id = $1",
            id
        );

        if (result.empty()) return std::nullopt;

        User user;
        user.id = result[0]["id"].as<int>();
        user.user_name = result[0]["user_name"].as<std::string>();
        user.password_hash = result[0]["password_hash"].as<std::string>();
        user.created_at = result[0]["created_at"].c_str();

        if (result[0]["last_login"].is_null())
            user.last_login = std::nullopt;
        else
            user.last_login = result[0]["last_login"].c_str();

        return user;

    } catch (...) {
        return std::nullopt;
    }
}

std::optional<User> DatabaseManager::login(const std::string& username,
                                           const std::string& passwordHash) {
    try {
        pqxx::work tx(getConnection());

        pqxx::result result = tx.exec_params(
            "SELECT id, user_name, password_hash, created_at, last_login "
            "FROM app_user WHERE user_name = $1 AND password_hash = $2",
            username,
            passwordHash
        );

        if (result.empty()) return std::nullopt;

        User user;
        user.id = result[0]["id"].as<int>();
        user.user_name = result[0]["user_name"].as<std::string>();
        user.password_hash = result[0]["password_hash"].as<std::string>();
        user.created_at = result[0]["created_at"].c_str();

        if (result[0]["last_login"].is_null())
            user.last_login = std::nullopt;
        else
            user.last_login = result[0]["last_login"].c_str();

        return user;

    } catch (...) {
        return std::nullopt;
    }
}

bool DatabaseManager::createUser(const std::string& username,
                                 const std::string& passwordHash) {
    try {
        pqxx::work tx(getConnection());

        pqxx::result result = tx.exec_params(
            "INSERT INTO app_user (user_name, password_hash) "
            "VALUES ($1, $2) "
            "ON CONFLICT (user_name) DO NOTHING "
            "RETURNING id",
            username,
            passwordHash
        );

        tx.commit();
        return !result.empty();

    } catch (...) {
        return false;
    }
}

int DatabaseManager::createUserAndReturnId(const std::string& username,
                                           const std::string& passwordHash) {
    try {
        pqxx::work tx(getConnection());

        pqxx::result result = tx.exec_params(
            "INSERT INTO app_user (user_name, password_hash) "
            "VALUES ($1, $2) "
            "ON CONFLICT (user_name) DO NOTHING "
            "RETURNING id",
            username,
            passwordHash
        );

        tx.commit();

        if (result.empty()) return -1;
        return result[0]["id"].as<int>();

    } catch (...) {
        return -1;
    }
}

bool DatabaseManager::updateLastLogin(int userId) {
    try {
        pqxx::work tx(getConnection());

        pqxx::result result = tx.exec_params(
            "UPDATE app_user SET last_login = NOW() WHERE id = $1",
            userId
        );

        tx.commit();
        return result.affected_rows() > 0;

    } catch (...) {
        return false;
    }
}