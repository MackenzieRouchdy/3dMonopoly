#include <UnitTest++/UnitTest++.h>
#include "TestContext.hpp"
#include "Code.hpp"

SUITE(MonopolyLobbyTests) {

    // --- TEST 4 : CRÉATION DU LOBBY PAR LE CLIENT 1 ---
    TEST(Test_04_CreateLobby) {
        json createLobby = {
            {"mainID", 2}, // LOBBY
            {"subID", 1},  // CREATE
            {"clientID", TestContext::id1},
            {"data", {
                {"username", "player_test_1"},
                {"mapID", 1},
                {"numberTurn", 50},
                {"moneyStart", 1500}
            }}
        };

        TestContext::c1->send(TestContext::h1, createLobby.dump(), websocketpp::frame::opcode::text);
        
        // On poll jusqu'à recevoir la réponse avec le matchID
        for(int i=0; i<10; i++) { 
            TestContext::c1->poll(); 
            std::this_thread::sleep_for(std::chrono::milliseconds(50)); 
        }

        // Vérifications
        CHECK_EQUAL(2, TestContext::lastResponse1["mainID"]);
        CHECK_EQUAL(1, TestContext::lastResponse1["subID"]);
        CHECK_EQUAL(false, TestContext::lastResponse1["erreur"].get<bool>());
        
        // On récupère le matchID pour le test suivant
        TestContext::currentMatchID = TestContext::lastResponse1["data"]["matchID"];
        
        CHECK(TestContext::currentMatchID >= 0);
        printf("[OK] Lobby créé. MatchID : %d\n", TestContext::currentMatchID);
    }

    // --- TEST 5 : REJOINDRE LE LOBBY (CLIENT 2) ---
    TEST(Test_05_JoinLobby) {
        // On s'assure que le matchID a bien été récupéré au test précédent
        CHECK(TestContext::currentMatchID != -1);

        json joinLobby = {
            {"mainID", 2},
            {"subID", 3}, // JOIN
            {"clientID", TestContext::id2},
            {"data", {
                {"matchID", TestContext::currentMatchID},
                {"username", "player_test_2"}
            }}
        };

        // Client 2 envoie la demande
        TestContext::c2->send(TestContext::h2, joinLobby.dump(), websocketpp::frame::opcode::text);
        
        // On poll les DEUX clients car le serveur va envoyer des messages aux deux
        for(int i=0; i<15; i++) { 
            TestContext::c1->poll(); 
            TestContext::c2->poll(); 
            std::this_thread::sleep_for(std::chrono::milliseconds(50)); 
        }

        // 1. Vérification pour le Client 2 (Confirmation de join)
        CHECK_EQUAL(2, TestContext::lastResponse2["mainID"]);
        CHECK_EQUAL(3, TestContext::lastResponse2["subID"]);
        CHECK(TestContext::lastResponse2["data"].contains("players"));
        printf("[OK] Client 2 a rejoint le lobby et reçu la liste des joueurs.\n");

        // 2. Vérification pour le Client 1 (Notification Event)
        // MainID 4 (EVENT), SubID 2 (LOBBY_PLAYER_JOINED)
        CHECK_EQUAL(4, TestContext::lastResponse1["mainID"]);
        CHECK_EQUAL(2, TestContext::lastResponse1["subID"]);
        CHECK_EQUAL(Codes::SubID::EventType::LOBBY_PLAYER_JOINED, TestContext::lastResponse1["data"]["eventType"].get<int>());
        
        // Vérification du payload de l'event
        CHECK_EQUAL(TestContext::id2, TestContext::lastResponse1["data"]["payload"]["clientID"].get<int>());
        
        printf("[OK] Client 1 a bien reçu la notification de l'arrivée du Client 2.\n");
    }

    TEST(Test_06_FullGameLaunchSequence) {
        // --- ÉTAPE 1 : CLIENT 1 SE MET PRÊT ---
        json p1Ready = {
            {"mainID", 2},
            {"subID", 4}, // SET_READY
            {"clientID", TestContext::id1},
            {"data", { {"matchID", TestContext::currentMatchID} }}
        };
        TestContext::c1->send(TestContext::h1, p1Ready.dump(), websocketpp::frame::opcode::text);
        
        // On poll les deux pour intercepter le broadcast "READY"
        for(int i=0; i<10; i++) { 
            TestContext::c1->poll(); TestContext::c2->poll(); 
            std::this_thread::sleep_for(std::chrono::milliseconds(50)); 
        }

        // Vérification broadcast READY pour Client 1
        CHECK_EQUAL(4, TestContext::lastResponse2["mainID"]); // Reçu par Client 2
        CHECK_EQUAL(Codes::SubID::EventType::ET_READY, TestContext::lastResponse2["data"]["eventType"].get<int>());
        CHECK_EQUAL(TestContext::id1, TestContext::lastResponse2["data"]["payload"]["clientID"].get<int>());

        // --- ÉTAPE 2 : CLIENT 2 SE MET PRÊT ---
        json p2Ready = {
            {"mainID", 2},
            {"subID", 4},
            {"clientID", TestContext::id2},
            {"data", { {"matchID", TestContext::currentMatchID} }}
        };
        TestContext::c2->send(TestContext::h2, p2Ready.dump(), websocketpp::frame::opcode::text);
        
        for(int i=0; i<10; i++) { 
            TestContext::c1->poll(); TestContext::c2->poll(); 
            std::this_thread::sleep_for(std::chrono::milliseconds(50)); 
        }

        // Vérification broadcast READY pour Client 2 reçu par Client 1
        CHECK_EQUAL(4, TestContext::lastResponse1["mainID"]);
        CHECK_EQUAL(Codes::SubID::EventType::ET_READY, TestContext::lastResponse1["data"]["eventType"].get<int>());
        CHECK_EQUAL(TestContext::id2, TestContext::lastResponse1["data"]["payload"]["clientID"].get<int>());

        // --- ÉTAPE 3 : LES DEUX ENVOIENT LE SIGNAL DE LANCEMENT (START) ---
        json startMsg1 = {
            {"mainID", 2}, {"subID", 5}, // LAUNCH
            {"clientID", TestContext::id1},
            {"data", { {"matchID", TestContext::currentMatchID} }}
        };
        json startMsg2 = {
            {"mainID", 2}, {"subID", 5},
            {"clientID", TestContext::id2},
            {"data", { {"matchID", TestContext::currentMatchID} }}
        };

        TestContext::c1->send(TestContext::h1, startMsg1.dump(), websocketpp::frame::opcode::text);
        TestContext::c2->send(TestContext::h2, startMsg2.dump(), websocketpp::frame::opcode::text);

        // --- ÉTAPE 4 : RÉCEPTION DU TURN_CHANGED ---
        // Le serveur ne l'envoie que quand TOUT LE MONDE a envoyé le subID 5
        for(int i=0; i<20; i++) { 
            TestContext::c1->poll(); TestContext::c2->poll(); 
            std::this_thread::sleep_for(std::chrono::milliseconds(50)); 
        }

        // On vérifie que le jeu a commencé (MainID 4, Event TURN_CHANGED)
        CHECK_EQUAL(4, TestContext::lastResponse1["mainID"]);
        CHECK_EQUAL(Codes::SubID::EventType::TURN_CHANGED, TestContext::lastResponse1["data"]["eventType"].get<int>());
        
        int currentTurnID = TestContext::lastResponse1["data"]["payload"]["currentClientID"].get<int>();
        CHECK(currentTurnID == TestContext::id1 || currentTurnID == TestContext::id2);

        printf("[OK] Partie lancée ! C'est au tour du client %d\n", currentTurnID);
    }
}
