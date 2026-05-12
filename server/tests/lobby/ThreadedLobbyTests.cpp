#include <UnitTest++/UnitTest++.h>
#include "LobbyPlayer1Test.hpp"
#include "LobbyPlayer2Test.hpp"
#include "LobbyPlayer3Test.hpp"
#include "Player1Context.hpp"
#include "Player2Context.hpp"
#include "Player3Context.hpp"
#include "IPlayer.hpp"
#include "MatchManager.hpp"
#include "Match.hpp"
#include "Code.hpp"
#include <thread>
#include <chrono>
#include <atomic>

SUITE(ThreadedLobbySuite) {
    TEST(Test_Threaded_Lobby_Creation_And_Start) {
        printf("\n--- DÉBUT DU TEST LOBBY THREADÉ ---\n");
        printf("--- P1=GREEDY | P2=LUCKY | P3=THIEF ---\n");

        std::atomic<int> sharedMatchID(-1);
        MatchManager* mm = MatchManager::getInstance();

        std::thread t1(runPlayer1LobbySequence, std::ref(sharedMatchID), mm);
        std::thread t2(runPlayer2LobbySequence, std::ref(sharedMatchID), mm);
        std::thread t3(runPlayer3LobbySequence, std::ref(sharedMatchID), mm);

        t1.join();
        t2.join();
        t3.join();

        printf("\n--- VÉRIFICATION FINALE (orchestrateur) ---\n");
        int finalMatchID = sharedMatchID.load();
        CHECK(finalMatchID != -1);

        if (finalMatchID != -1) {
            Match* match = mm->getMatchByMatchID(finalMatchID);
            CHECK(match != nullptr);
            // Attendre que la partie démarre
            for (int i = 0; i < 50; i++) {
                if (match && match->isPlaying()) break;
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
            if (match) {
                CHECK_EQUAL(3, (int)match->getAllClientID().size());
                CHECK(match->isPlaying());

                const IPlayer& p1 = match->getGameState().getPlayer(Player1Context::id);
                const IPlayer& p2 = match->getGameState().getPlayer(Player2Context::id);
                const IPlayer& p3 = match->getGameState().getPlayer(Player3Context::id);

                CHECK_EQUAL(Codes::PlayerClass::GREEDY, p1.getPlayerClass());
                CHECK_EQUAL(Codes::PlayerClass::LUCKY,  p2.getPlayerClass());
                CHECK_EQUAL(Codes::PlayerClass::THIEF,  p3.getPlayerClass());

                printf("  [FINAL] matchID=%d | joueurs=%d | isPlaying=%d | currentPlayerID=%d\n",
                    finalMatchID,
                    (int)match->getAllClientID().size(),
                    (int)match->isPlaying(),
                    match->getCurrentPlayerID());
                printf("  [FINAL] P1 classe=GREEDY | P2 classe=LUCKY | P3 classe=THIEF\n");
                printf("  [FINAL] P1 argent=%d | P2 argent=%d | P3 argent=%d\n",
                    p1.getMoney(), p2.getMoney(), p3.getMoney());
            }
        }
        printf("--- FIN DU TEST LOBBY ---\n");
    }
}
