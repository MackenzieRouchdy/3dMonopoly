#include <UnitTest++/UnitTest++.h>
#include "GamePlayer1Test.hpp"
#include "GamePlayer2Test.hpp"
#include "GamePlayer3Test.hpp"
#include "Player1Context.hpp"
#include "Player2Context.hpp"
#include "Player3Context.hpp"
#include "MatchManager.hpp"
#include "Match.hpp"
#include "GameState.hpp"
#include "IPlayer.hpp"
#include "CmdRollDice.hpp"
#include "StatePlaying.hpp"
#include "Code.hpp"
#include "TestLogger.hpp"
#include <thread>
#include <chrono>
#include <atomic>

SUITE(ThreadedGameSuite) {

    TEST(Test_Complete_Game_Simulation) {
        TLOG("\n\n════════════════════════════════════════════════════════════\n");
        TLOG("     SIMULATION COMPLETE - 40 MECANIQUES TESTEES\n");
        TLOG("     P1=GREEDY | P2=LUCKY | P3=THIEF\n");
        TLOG("════════════════════════════════════════════════════════════\n\n");

        MatchManager* mm = MatchManager::getInstance();
        Match* match = mm->getMatchByClientID(Player1Context::id);
        CHECK(match != nullptr);
        if (!match) { TLOG("[GAME] ERREUR: Aucun match!\n"); return; }

        CHECK(match->isPlaying());
        bool isStatePlaying = (dynamic_cast<StatePlaying*>(&match->getState()) != nullptr);
        CHECK(isStatePlaying);
        TLOG("[GAME] StatePlaying ✓\n");

        int mID = -1;
        for (int id = 1; id <= 10; id++) {
            Match* m = mm->getMatchByMatchID(id);
            if (m && m->isPlaying() && m->hasPlayer(Player1Context::id)) {
                mID = id; break;
            }
        }
        CHECK(mID != -1);

        std::atomic<int> sharedMatchID(mID);
        TLOG("[GAME] Match id=%d | P1=%d(GREEDY) | P2=%d(LUCKY) | P3=%d(THIEF)\n",
            mID, Player1Context::id, Player2Context::id, Player3Context::id);

        const IPlayer& p1 = match->getGameState().getPlayer(Player1Context::id);
        const IPlayer& p2 = match->getGameState().getPlayer(Player2Context::id);
        const IPlayer& p3 = match->getGameState().getPlayer(Player3Context::id);
        CHECK_EQUAL(Codes::PlayerClass::GREEDY, p1.getPlayerClass());
        CHECK_EQUAL(Codes::PlayerClass::LUCKY,  p2.getPlayerClass());
        CHECK_EQUAL(Codes::PlayerClass::THIEF,  p3.getPlayerClass());
        TLOG("[GAME] Classes verifiees ✓\n\n");

        std::thread t1(runPlayer1GameSequence, std::ref(sharedMatchID), mm);
        std::thread t2(runPlayer2GameSequence, std::ref(sharedMatchID), mm);
        std::thread t3(runPlayer3GameSequence, std::ref(sharedMatchID), mm);

        t1.join();
        t2.join();
        t3.join();

        TLOG("\n════════════════════════════════════════════════════════════\n");
        TLOG("     VERIFICATION FINALE\n");
        TLOG("════════════════════════════════════════════════════════════\n");

        match = mm->getMatchByMatchID(mID);
        CHECK(match != nullptr);
        if (match) {
            bool p2Bankrupt = match->getGameState().getPlayer(Player2Context::id).isBankrupt();
            bool p3Bankrupt = match->getGameState().getPlayer(Player3Context::id).isBankrupt();

            TLOG("[FINAL] P1 argent=%d | position=%d\n",
                match->getPlayerMoney(Player1Context::id),
                match->getPlayerPosition(Player1Context::id));
            TLOG("[FINAL] P2 faillite=%s | P3 faillite=%s\n",
                p2Bankrupt ? "OUI ✓" : "NON ✗",
                p3Bankrupt ? "OUI ✓" : "NON ✗");

            CHECK(p2Bankrupt);
            CHECK(p3Bankrupt);
            CHECK(match->isGameFinishedCondition());

            TLOG("[FINAL] Partie terminee : %s\n",
                match->isGameFinishedCondition() ? "OUI ✓" : "NON ✗");
            TLOG("[FINAL] P1 (GREEDY) GAGNE ! ✓\n");
        }

        TLOG("\n════════════════════════════════════════════════════════════\n");
        TLOG("     FIN DE LA SIMULATION\n");
        TLOG("════════════════════════════════════════════════════════════\n");
    }
}
