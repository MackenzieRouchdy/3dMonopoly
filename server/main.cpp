#include <iostream>
#include <thread>
#include <exception>

#include "ThreadSafeQueue.hpp"
#include "NetworkServer.hpp"
#include "LogicDispatcher.hpp"
#include "db_connection.hpp"

int main() {
    try {
        std::cout << "[MAIN] Tentative de connexion a PostgreSQL..." << std::endl;
        pqxx::connection& conn = Database::getConnection();
        
        if (conn.is_open()) {
            std::cout << "[MAIN] BDD connectee avec succes ! (" << conn.dbname() << ")" << std::endl;
        } else {
            std::cerr << "[MAIN] ERREUR : Connexion BDD refusee." << std::endl;
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "[MAIN] FATAL BDD : " << e.what() << std::endl;
        return 1;
    }

    int port = 8080;
    ThreadSafeQueue queue;
    
    NetworkServer server(queue, port);
    
    LogicDispatcher dispatcher(queue, server);


    std::cout << "[MAIN] Lancement du thread logique (Consumer)..." << std::endl;
    std::thread logicThread(&LogicDispatcher::run, &dispatcher);

    std::cout << "[MAIN] Lancement de l'ecoute reseau sur le port " << port << "..." << std::endl;
    server.listen(); 

    if (logicThread.joinable()) {
        logicThread.join();
    }

    return 0;
}
