#include <UnitTest++/UnitTest++.h>
#include "ConnexionPlayer1Test.hpp"
#include "ConnexionPlayer2Test.hpp"
#include "ConnexionPlayer3Test.hpp"
#include <thread>
#include <chrono>

SUITE(MonopolyServerTests) {
    TEST(Test_00_Threaded_Connexion) {
        printf("\n--- DÉBUT DU TEST CONNEXION THREADÉ ---\n");

        // Séquentiel pour garantir P1=ID1, P2=ID2, P3=ID3
        std::thread t1(runPlayer1ConnexionSequence);
        t1.join();

        std::thread t2(runPlayer2ConnexionSequence);
        t2.join();

        std::thread t3(runPlayer3ConnexionSequence);
        t3.join();

        printf("[OK] Test connexion threadé terminé.\n");
    }
}
