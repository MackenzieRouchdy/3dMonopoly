#include <iostream>
#include "DatabaseManager.hpp"

int main() {
    try {
        std::cout << "=== TEST DatabaseManager ===" << std::endl;

        // Test connexion
        auto& conn = DatabaseManager::getConnection();
        std::cout << "Connexion OK" << std::endl;

        // Test requête simple
        pqxx::work tx(conn);
        pqxx::result r = tx.exec("SELECT 1");

        std::cout << "Requete SQL OK, resultat = "
                  << r[0][0].as<int>() << std::endl;

        // Test create user
        int id = DatabaseManager::createUserAndReturnId("test_user", "123");

        if (id == -1) {
            std::cout << "Utilisateur deja existant" << std::endl;
        } else {
            std::cout << "Utilisateur cree avec id = " << id << std::endl;
        }

        // Test find user
        auto user = DatabaseManager::findUserById(id);

        if (user) {
            std::cout << "Utilisateur trouve : " << user->user_name << std::endl;
        } else {
            std::cout << "Utilisateur non trouve" << std::endl;
        }

        // Test update login
        if (DatabaseManager::updateLastLogin(id)) {
            std::cout << "last_login mis a jour" << std::endl;
        }

        std::cout << "=== FIN TEST ===" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
    }

    return 0;
}