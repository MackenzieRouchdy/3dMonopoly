#include <iostream>
#include <thread>
#include <chrono>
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

        std::cout << "Serveur en attente..." << std::endl;

        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(60));
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur connexion BDD : " << e.what() << std::endl;
        return 1;
    }

    return 0;
}