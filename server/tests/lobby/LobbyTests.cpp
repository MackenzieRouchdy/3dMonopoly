#include <UnitTest++/UnitTest++.h>
#include "TestContext.hpp"
#include "Code.hpp"

SUITE(MonopolyLobbyTests) {

    // --- TEST 4 : CRÉATION DU LOBBY PAR LE CLIENT 1 ---
    TEST(Test_04_CreateLobby) {
        json createLobby = {
            {"mainID", 2},
            {"subID", 1},
            {"clientID", TestContext::id1},
            {"data", {
                {"username", "player_test_1"},
                {"mapID", 1},
                {"numberTurn", 50},
                {"moneyStart", 1500}
            }}
        };
        TestContext::c1->send(TestContext::h1, createLobby.dump(), websocketpp::frame::opcode::text);

        for(int i=0; i<10; i++) {
            TestContext::c1->poll();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        // lastResponse1 = réponse directe mainID=2
        CHECK_EQUAL(2, TestContext::lastResponse1["mainID"]);
        CHECK_EQUAL(1, TestContext::lastResponse1["subID"]);
        CHECK_EQUAL(false, TestContext::lastResponse1["erreur"].get<bool>());

        TestContext::currentMatchID = TestContext::lastResponse1["data"]["matchID"];
        CHECK(TestContext::currentMatchID >= 0);
        printf("[OK] Lobby créé. MatchID : %d\n", TestContext::currentMatchID);
    }

    // --- TEST 5 : REJOINDRE LE LOBBY (CLIENT 2) ---
    TEST(Test_05_JoinLobby) {
        CHECK(TestContext::currentMatchID != -1);

        json joinLobby = {
            {"mainID", 2},
            {"subID", 2},
            {"clientID", TestContext::id2},
            {"data", {
                {"matchID", TestContext::currentMatchID},
                {"username", "player_test_2"}
            }}
        };

        TestContext::c2->send(TestContext::h2, joinLobby.dump(), websocketpp::frame::opcode::text);

        for(int i=0; i<15; i++) {
            TestContext::c1->poll();
            TestContext::c2->poll();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        // Vérification pour J2 — réponse directe
        CHECK_EQUAL(false, TestContext::lastResponse2["erreur"].get<bool>());
        CHECK(TestContext::lastResponse2["data"].contains("players"));
        printf("[OK] Client 2 a rejoint le lobby et reçu la liste des joueurs.\n");

        // Vérification pour J1 — broadcast
        json event1 = TestContext::findEvent(TestContext::messages1, Codes::EventType::LOBBY_PLAYER_JOINED);
        CHECK(!event1.empty());
        if (!event1.empty()) {
            CHECK_EQUAL(Codes::EventType::LOBBY_PLAYER_JOINED, event1["data"]["eventType"].get<int>());
            CHECK_EQUAL(TestContext::id2, event1["data"]["payload"]["clientID"].get<int>());
        }
        printf("[OK] Client 1 a bien reçu la notification de l'arrivée du Client 2.\n");
    }

    TEST(Test_06_FullGameLaunchSequence) {
        // --- ÉTAPE 1 : CLIENT 1 SE MET PRÊT ---
        json p1Ready = {
            {"mainID", 2},
            {"subID", 4},
            {"clientID", TestContext::id1},
            {"data", { {"matchID", TestContext::currentMatchID} }}
        };
        TestContext::c1->send(TestContext::h1, p1Ready.dump(), websocketpp::frame::opcode::text);

        for(int i=0; i<10; i++) {
            TestContext::c1->poll(); TestContext::c2->poll();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        // J2 doit recevoir le broadcast ET_READY pour J1
        json readyEvent2 = TestContext::findEvent(TestContext::messages2, Codes::EventType::ET_READY);
        CHECK(!readyEvent2.empty());
        if (!readyEvent2.empty()) {
            CHECK_EQUAL(TestContext::id1, readyEvent2["data"]["payload"]["clientID"].get<int>());
        }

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

        // J1 doit recevoir le broadcast ET_READY pour J2
        json readyEvent1 = TestContext::findEvent(TestContext::messages1, Codes::EventType::ET_READY);
        CHECK(!readyEvent1.empty());
        if (!readyEvent1.empty()) {
            CHECK_EQUAL(TestContext::id2, readyEvent1["data"]["payload"]["clientID"].get<int>());
        }

        // --- ÉTAPE 3 : LES DEUX ENVOIENT START ---
        json startMsg1 = {
            {"mainID", 2}, {"subID", 5},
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

        for(int i=0; i<20; i++) {
            TestContext::c1->poll(); TestContext::c2->poll();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        // Vérifier TURN_CHANGED reçu par les deux
        json turnEvent1 = TestContext::findEvent(TestContext::messages1, Codes::EventType::TURN_CHANGED);
        CHECK(!turnEvent1.empty());
        if (!turnEvent1.empty()) {
            int currentTurnID = turnEvent1["data"]["payload"]["currentClientID"].get<int>();
            CHECK(currentTurnID == TestContext::id1 || currentTurnID == TestContext::id2);
            printf("[OK] Partie lancée ! C'est au tour du client %d\n", currentTurnID);

            // Sauvegarder dans lastResponse1 pour GameTests
            TestContext::lastResponse1 = turnEvent1;
        }
    }
}
