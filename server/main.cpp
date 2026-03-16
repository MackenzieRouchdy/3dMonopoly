#include <iostream>
#include <pqxx/pqxx>
#include "database/access/db_connection.hpp"

int main() {
    std::cout << "monopoly_server starting..." << std::endl;

    try {
        pqxx::connection& conn = Database::getConnection();

        if (conn.is_open()) {
            std::cout << "Connexion PostgreSQL reussie." << std::endl;
            std::cout << "Base connectee : " << conn.dbname() << std::endl;
        }

        pqxx::work tx(conn);
        pqxx::result r = tx.exec("SELECT 1 AS test");

        std::cout << "Requete SQL OK, resultat = " << r[0]["test"].as<int>() << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur connexion BDD : " << e.what() << std::endl;
    }

    return 0;
}