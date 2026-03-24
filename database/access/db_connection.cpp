#include "db_connection.hpp"
#include <stdexcept>

pqxx::connection& Database::getConnection() {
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