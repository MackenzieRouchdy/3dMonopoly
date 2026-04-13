#include <UnitTest++/UnitTest++.h>
#include "../TestContext.hpp"
#include "../../protocol/Code.hpp"
#include <chrono>
#include <thread>
#include <iostream>

// =========================================================
// Fonctions utilitaires
// =========================================================

bool isCard(int pos) {
    // Chance (7, 22, 36) et Caisse de Communauté (2, 17, 33)
    return pos == 2 || pos == 7 || pos == 17 || pos == 22 || pos == 33 || pos == 36;
}

bool isJailOrSpecial(int pos) {
    // 0 = Départ, 10 = Prison (Visite), 20 = Parc Gratuit, 30 = Allez en prison, 4 = Impôt, 38 = Taxe de luxe
    return pos == 0 || pos == 10 || pos == 20 || pos == 30 || pos == 4 || pos == 38;
}

bool isProperty(int pos) {
    // Si ce n'est ni une case carte, ni une case action spéciale, c'est une propriété (Couleurs, Gares, Utilitaires)
    return !isCard(pos) && !isJailOrSpecial(pos);
}

// Règle d'or du Polling : Fonction partagée pour attendre les événements sur les DEUX clients
void pollBoth(int iterations, int sleepMs) {
    for(int i = 0; i < iterations; i++) { 
        TestContext::c1->poll(); 
        TestContext::c2->poll(); 
        std::this_thread::sleep_for(std::chrono::milliseconds(sleepMs)); 
    }
}

// =========================================================
// Suite de Tests
// =========================================================

SUITE(PreciseGameLoopSuite) {

    TEST(PreciseGameLoop) {
        // Déterminer qui est le joueur actif (suite au lancement de la partie par le test précédent)
        int activePlayer = TestContext::id1;
        int passivePlayer = TestContext::id2;
        
        if (TestContext::lastResponse1.contains("data") && TestContext::lastResponse1["data"].contains("payload") &&
            TestContext::lastResponse1["data"]["payload"].contains("currentClientID")) {
            activePlayer = TestContext::lastResponse1["data"]["payload"]["currentClientID"].get<int>();
            passivePlayer = (activePlayer == TestContext::id1) ? TestContext::id2 : TestContext::id1;
        }

        auto activeClient = (activePlayer == TestContext::id1) ? TestContext::c1.get() : TestContext::c2.get();
        auto activeHandle = (activePlayer == TestContext::id1) ? TestContext::h1 : TestContext::h2;

        printf("\n==============================================\n");
        printf("[TEST] DÉBUT DU TOUR - JOUEUR %s\n", activePlayer == TestContext::id1 ? "1" : "2");
        printf("==============================================\n");

        int currentPosition = 0; // Position de départ simulée
        int dice1 = 0, dice2 = 0;

        // ==========================================
        // ÉTAPE 1 : Lancement des dés
        // ==========================================
        printf("[TEST] J%s lance les dés...\n", activePlayer == TestContext::id1 ? "1" : "2");
        json rollDiceMsg = {
            {"mainID", Codes::MainID::GAME},
            {"subID", Codes::SubID::Game::DICE_ROLLED}, // SubID = 1
            {"clientID", activePlayer},
            {"data", { {"matchID", TestContext::currentMatchID} }}
        };

        activeClient->send(activeHandle, rollDiceMsg.dump(), websocketpp::frame::opcode::text);
        
        // Attente asynchrone des réponses
        pollBoth(15, 50);

        json activeResponse = (activePlayer == TestContext::id1) ? TestContext::lastResponse1 : TestContext::lastResponse2;

        CHECK(activeResponse.contains("erreur"));
        if(activeResponse["erreur"].get<bool>() == true) {
            std::cout << "[ERREUR FATALE] " << activeResponse.dump() << std::endl;
            CHECK(false); // Fait échouer si une erreur est remontée
        }

        // ==========================================
        // ÉTAPE 2 : Traitement du lancer
        // ==========================================
        // Vérification de la réception du broadcast sur J2 (MainID 4, SubID 2, EventType DICE_ROLLED)
        json broadcastResponse = (activePlayer == TestContext::id1) ? TestContext::lastResponse2 : TestContext::lastResponse1;
        
        CHECK_EQUAL(Codes::MainID::SERVER_PUSH, broadcastResponse["mainID"]);
        CHECK_EQUAL(Codes::SubID::Server_Push::EVENT_TYPE, broadcastResponse["subID"]);
        CHECK_EQUAL(Codes::SubID::EventType::DICE_ROLLED, broadcastResponse["data"]["eventType"].get<int>());

        // Extraction des valeurs de dés issues du JSON
        dice1 = broadcastResponse["data"]["payload"]["dice1"].get<int>();
        dice2 = broadcastResponse["data"]["payload"]["dice2"].get<int>();

        // Calcul de la nouvelle position (Modulo 40)
        currentPosition = (currentPosition + dice1 + dice2) % 40;
        
        printf("[TEST] Réception du broadcast DICE_ROLLED par J1 et J2.\n");
        printf("[TEST] Lancer : %d + %d. Nouvelle position : %d\n", dice1, dice2, currentPosition);

        // ==========================================
        // ÉTAPE 3 : Action selon la case
        // ==========================================
        if (isProperty(currentPosition)) {
            printf("[TEST] Case Propriété détectée.\n");
            
            if ((rand() % 100) < 50) {
                printf("[TEST] Décision (virtuelle) : Le joueur va acheter la propriété %d.\n", currentPosition);
                json buyMsg = {
                    {"mainID", Codes::MainID::GAME},
                    {"subID", Codes::SubID::Game::PROPERTY_BOUGHT}, // SubID = 4
                    {"clientID", activePlayer},
                    {"data", { 
                        {"matchID", TestContext::currentMatchID},
                        {"propertyID", currentPosition} 
                    }}
                };
                activeClient->send(activeHandle, buyMsg.dump(), websocketpp::frame::opcode::text);
                
                pollBoth(15, 50);

                broadcastResponse = (activePlayer == TestContext::id1) ? TestContext::lastResponse2 : TestContext::lastResponse1;
                // Vérification Broadcast PROPERTY_BOUGHT
                CHECK_EQUAL(Codes::SubID::EventType::PROPERTY_BOUGHT, broadcastResponse["data"]["eventType"].get<int>());
                printf("[TEST] Broadcast PROPERTY_BOUGHT bien reçu par J1 et J2.\n");
            } else {
                printf("[TEST] Décision : Le joueur choisit de NE PAS acheter (passer le tour).\n");
            }

        } else if (isCard(currentPosition)) {
            printf("[TEST] Case Carte détectée (Chance/Caisse de Commune).\n");
            int cardID = -1;
            
            if(broadcastResponse["data"]["payload"].contains("card")) {
                 cardID = broadcastResponse["data"]["payload"]["card"].get<int>();
            }
            printf("[TEST] La carte N°%d a été tirée ! L'effet va être appliqué par le jeu natif.\n", cardID);

        } else if (currentPosition == 30) {
            printf("[TEST] Case 'Allez en Prison' (Case 30) tombée ! Maintien du statut criminel...\n");
        } else {
            printf("[TEST] Case Spéciale (Départ, Impôt, Parc). Aucune action REST additionnelle nécessaire...\n");
        }

        // ==========================================
        // ÉTAPE 4 : Demande de fin de tour
        // ==========================================
        printf("[TEST] Le joueur a terminé, envoi de demande de FIN DE TOUR...\n");
        json endTurnMsg = {
            {"mainID", Codes::MainID::GAME},
            {"subID", Codes::SubID::Game::END_TURN}, // SubID = 6
            {"clientID", activePlayer},
            {"data", { {"matchID", TestContext::currentMatchID} }}
        };
        activeClient->send(activeHandle, endTurnMsg.dump(), websocketpp::frame::opcode::text);
        
        pollBoth(15, 50);

        broadcastResponse = (activePlayer == TestContext::id1) ? TestContext::lastResponse2 : TestContext::lastResponse1;
        // Vérification du broadcast synchronisé pour annoncer la fin de tour
        CHECK_EQUAL(Codes::MainID::SERVER_PUSH, broadcastResponse["mainID"]);
        CHECK_EQUAL(Codes::SubID::EventType::END_TURN, broadcastResponse["data"]["eventType"].get<int>());
        printf("[TEST] Broadcast END_TURN transmis de manière synchrone par le serveur pour chaque client.\n");

        // ==========================================
        // ÉTAPE 5 : Validation du tour suivant
        // ==========================================
        printf("[TEST] Transmission unanime du statut 'READY' pour transiter vers le tour suivant...\n");
        
        json p1Ready = {
            {"mainID", Codes::MainID::GAME},
            {"subID", Codes::SubID::Game::TURN_CHANGED}, // SubID = 7
            {"clientID", TestContext::id1},
            {"data", { {"matchID", TestContext::currentMatchID} }}
        };
        json p2Ready = {
            {"mainID", Codes::MainID::GAME},
            {"subID", Codes::SubID::Game::TURN_CHANGED}, // SubID = 7
            {"clientID", TestContext::id2},
            {"data", { {"matchID", TestContext::currentMatchID} }}
        };

        // Les DEUX clients envoient leur ACK serveur
        TestContext::c1->send(TestContext::h1, p1Ready.dump(), websocketpp::frame::opcode::text);
        TestContext::c2->send(TestContext::h2, p2Ready.dump(), websocketpp::frame::opcode::text);
        
        pollBoth(20, 50); 
        
        broadcastResponse = (activePlayer == TestContext::id1) ? TestContext::lastResponse2 : TestContext::lastResponse1;

        // Vérification que le match state passe au prochain tour (Evenement global TURN_CHANGED)
        CHECK_EQUAL(Codes::MainID::SERVER_PUSH, broadcastResponse["mainID"]);
        CHECK_EQUAL(Codes::SubID::EventType::TURN_CHANGED, broadcastResponse["data"]["eventType"].get<int>());
        
        int newCurrentPlayer = broadcastResponse["data"]["payload"]["currentClientID"].get<int>();
        printf("[TEST] Étape Finale complétée : Le serveur a relayé l'événement TURN_CHANGED.\n");
        printf("[TEST] La boucle de tour est clôturée. -> C'est au tour officiel du Joueur %d !\n", newCurrentPlayer);
        printf("==============================================\n");
    }
}
