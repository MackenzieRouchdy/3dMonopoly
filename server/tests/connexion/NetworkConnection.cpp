#include <UnitTest++/UnitTest++.h>

#include "ConnexionPlayer1Test.hpp"
#include "ConnexionPlayer2Test.hpp"
#include "ConnexionPlayer3Test.hpp"

#include <thread>
#include <chrono>
#include <cstdio>

SUITE(MonopolyServerTests) {

    TEST(Test_00_Threaded_Connexion) {
        printf("\n--- DÉBUT DU TEST CONNEXION THREADÉ ---\n");

        /*
         * IMPORTANT :
         * On connecte les joueurs dans un ordre fixe pour stabiliser les clientID.
         *
         * Objectif :
         * P1 -> clientID 1
         * P2 -> clientID 2
         * P3 -> clientID 3
         *
         * Même si le test s'appelle encore "threadé", cette partie est volontairement
         * séquentielle pour éviter que le serveur attribue les IDs dans un ordre aléatoire.
         */
        runPlayer1ConnexionSequence();

        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        runPlayer2ConnexionSequence();

        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        runPlayer3ConnexionSequence();

        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        printf("[OK] Test connexion threadé terminé.\n");
    }
}
