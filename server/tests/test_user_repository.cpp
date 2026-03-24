#include <iostream>
#include <ctime>
#include <pqxx/pqxx>
#include "database/access/db_connection.hpp"
#include "database/access/user_repository.hpp"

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
        tx.commit();

        std::string username = "test_user_" + std::to_string(std::time(nullptr));
        std::string passwordHash = "hash123";

        std::cout << "\n=== TEST createUserAndReturnId ===" << std::endl;
        int newId = UserRepository::createUserAndReturnId(username, passwordHash);
        if (newId == -1) {
            std::cerr << "Echec createUserAndReturnId" << std::endl;
            return 1;
        }
        std::cout << "Utilisateur cree avec id = " << newId << std::endl;

        std::cout << "\n=== TEST findById ===" << std::endl;
        auto userById = UserRepository::findById(newId);
        if (!userById.has_value()) {
            std::cerr << "Echec findById" << std::endl;
            return 1;
        }
        std::cout << "Utilisateur trouve : " << userById->user_name << std::endl;

        std::cout << "\n=== TEST findByUsername ===" << std::endl;
        auto userByUsername = UserRepository::findByUsername(username);
        if (!userByUsername.has_value()) {
            std::cerr << "Echec findByUsername" << std::endl;
            return 1;
        }
        std::cout << "Utilisateur trouve par username, id = " << userByUsername->id << std::endl;

        std::cout << "\n=== TEST updateLastLogin ===" << std::endl;
        bool updated = UserRepository::updateLastLogin(newId);
        if (!updated) {
            std::cerr << "Echec updateLastLogin" << std::endl;
            return 1;
        }
        std::cout << "last_login mis a jour." << std::endl;

        std::cout << "\n=== TEST verification finale ===" << std::endl;
        auto updatedUser = UserRepository::findById(newId);
        if (!updatedUser.has_value()) {
            std::cerr << "Impossible de relire l'utilisateur." << std::endl;
            return 1;
        }

        std::cout << "id         = " << updatedUser->id << std::endl;
        std::cout << "user_name  = " << updatedUser->user_name << std::endl;
        std::cout << "created_at = " << updatedUser->created_at << std::endl;

        if (updatedUser->last_login.has_value()) {
            std::cout << "last_login = " << updatedUser->last_login.value() << std::endl;
        } else {
            std::cerr << "last_login est NULL" << std::endl;
            return 1;
        }

        std::cout << "\nTous les tests UserRepository sont OK." << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur connexion BDD / UserRepository : " << e.what() << std::endl;
        return 1;
    }

    return 0;
}