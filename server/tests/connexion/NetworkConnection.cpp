#include <UnitTest++/UnitTest++.h>
#include "TestContext.hpp"

SUITE(MonopolyServerTests) {

    // 1. Test de Connexion : Récupération des IDs
    TEST(Test_01_ConnectAndGetIDs) {
        TestContext::init();

        CHECK(TestContext::id1 >= 0);
        CHECK(TestContext::id2 >= 0);
        printf("[OK] Connexions établies. Client1: %d, Client2: %d\n", TestContext::id1, TestContext::id2);
    }

    // 2. Test de Création de Compte (Register)
    TEST(Test_02_RegisterAccount) {
        // STRUCTURE JSON STRICTE
        json reg = {
            {"mainID", 1},
            {"subID", 3},
            {"clientID", TestContext::id1}, // On utilise l'ID reçu à l'étape 1
            {"data", {
                {"username", "player_test_1"},
                {"password", "password123"}
            }}
        };

        TestContext::c1->send(TestContext::h1, reg.dump(), websocketpp::frame::opcode::text);
        
        // On poll pour laisser le serveur traiter la requête
        for(int i=0; i<10; i++) { TestContext::c1->poll(); std::this_thread::sleep_for(std::chrono::milliseconds(50)); }

        // Ici on vérifie que le serveur a répondu quelque chose
        CHECK(TestContext::lastResponse1.contains("mainID"));
        printf("[OK] Requête Register envoyée pour le client %d\n", TestContext::id1);
    }

    // 3. Test de Connexion de Compte (Login)
    TEST(Test_03_LoginAccount) {
        // STRUCTURE JSON STRICTE
        json login = {
            {"mainID", 1},
            {"subID", 1},
            {"clientID", TestContext::id1},
            {"data", {
                {"username", "player_test_1"},
                {"password", "password123"}
            }}
        };

        TestContext::c1->send(TestContext::h1, login.dump(), websocketpp::frame::opcode::text);
        
        for(int i=0; i<10; i++) { TestContext::c1->poll(); std::this_thread::sleep_for(std::chrono::milliseconds(50)); }

        CHECK(TestContext::lastResponse1.contains("mainID"));
        printf("[OK] Requête Login envoyée pour le client %d\n", TestContext::id1);
    }

    // 2. Test de Création de Compte (Register)
    TEST(Test_04_RegisterAccount) {
        // STRUCTURE JSON STRICTE
        json reg = {
            {"mainID", 1},
            {"subID", 3},
            {"clientID", TestContext::id2}, // On utilise l'ID reçu à l'étape 1
            {"data", {
                {"username", "player_test_2"},
                {"password", "password123"}
            }}
        };

        TestContext::c1->send(TestContext::h1, reg.dump(), websocketpp::frame::opcode::text);
        
        // On poll pour laisser le serveur traiter la requête
        for(int i=0; i<10; i++) { TestContext::c1->poll(); std::this_thread::sleep_for(std::chrono::milliseconds(50)); }

        // Ici on vérifie que le serveur a répondu quelque chose
        CHECK(TestContext::lastResponse1.contains("mainID"));
        printf("[OK] Requête Register envoyée pour le client %d\n", TestContext::id1);
    }

    // 3. Test de Connexion de Compte (Login)
    TEST(Test_05_LoginAccount) {
        // STRUCTURE JSON STRICTE
        json login = {
            {"mainID", 1},
            {"subID", 1},
            {"clientID", TestContext::id2},
            {"data", {
                {"username", "player_test_2"},
                {"password", "password123"}
            }}
        };

        TestContext::c1->send(TestContext::h1, login.dump(), websocketpp::frame::opcode::text);
        
        for(int i=0; i<10; i++) { TestContext::c1->poll(); std::this_thread::sleep_for(std::chrono::milliseconds(50)); }

        CHECK(TestContext::lastResponse1.contains("mainID"));
        printf("[OK] Requête Login envoyée pour le client %d\n", TestContext::id2);
    }
}