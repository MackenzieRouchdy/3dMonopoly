#include "LobbyPlayer3Test.hpp"
#include "Player1Context.hpp"
#include "Player3Context.hpp"
#include "Match.hpp"
#include "GameState.hpp"
#include "IPlayer.hpp"
#include "Code.hpp"
#include <UnitTest++/UnitTest++.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <functional>

static bool p3Poll(int maxTries, int msPerTry, std::function<bool()> condition) {
    for (int i = 0; i < maxTries; i++) {
        Player3Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(msPerTry));
        if (condition()) return true;
    }
    return false;
}

void runPlayer3LobbySequence(std::atomic<int>& sharedMatchID, MatchManager* mm) {
    if (Player3Context::id == -1 || !Player3Context::c) {
        printf("[P3] ERREUR: non connecté.\n");
        return;
    }
    printf("\n[P3] === DEBUT SÉQUENCE LOBBY (clientID=%d) ===\n", Player3Context::id);

    int mID = -1;
    bool gotMatch = p3Poll(80, 50, [&]() {
        mID = sharedMatchID.load();
        return mID != -1;
    });
    CHECK(gotMatch);
    if (mID == -1) {
        printf("[P3] ERREUR: MatchID non reçu.\n");
        return;
    }
    printf("[P3] Étape 1 – MatchID reçu: %d\n", mID);

    json joinLobby = {
        {"mainID", 2}, {"subID", 3},
        {"clientID", Player3Context::id},
        {"data", { {"matchID", mID}, {"username", "player_test_3"} }}
    };
    Player3Context::c->send(Player3Context::h, joinLobby.dump(), websocketpp::frame::opcode::text);

    bool joined = p3Poll(30, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->hasPlayer(Player3Context::id);
    });
    CHECK(joined);
    printf("[P3] Étape 2 – A rejoint le lobby %d\n", mID);

    {
        Match* match = mm->getMatchByMatchID(mID);
        CHECK(match != nullptr);
        if (match) {
            CHECK(match->isWaiting());
            CHECK(match->hasPlayer(Player3Context::id));
            CHECK_EQUAL(1500, match->getPlayerMoney(Player3Context::id));
            printf("  [SERVEUR] Joueurs dans match=%zu | P3 argent=%d\n",
                match->getPlayers().size(), match->getPlayerMoney(Player3Context::id));
        }
    }

    bool p1Ready = p3Poll(80, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->isPlayerReady(Player1Context::id);
    });
    CHECK(p1Ready);
    printf("[P3] Étape 3 – P1 est prêt\n");

    json p3ReadyMsg = {
        {"mainID", 2}, {"subID", 4},
        {"clientID", Player3Context::id},
        {"data", { {"matchID", mID}, {"classID", Codes::PlayerClass::THIEF} }}
    };
    Player3Context::c->send(Player3Context::h, p3ReadyMsg.dump(), websocketpp::frame::opcode::text);

    bool readyDone = p3Poll(40, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->isPlayerReady(Player3Context::id);
    });
    CHECK(readyDone);
    printf("[P3] Étape 4 – P3 ready avec classe THIEF\n");

    json startMsg = {
        {"mainID", 2}, {"subID", 5},
        {"clientID", Player3Context::id},
        {"data", { {"matchID", mID} }}
    };
    Player3Context::c->send(Player3Context::h, startMsg.dump(), websocketpp::frame::opcode::text);

    p3Poll(80, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->isPlaying();
    });

    {
        Match* match = mm->getMatchByMatchID(mID);
        CHECK(match != nullptr);
        if (match) {
            printf("  [P3 LOBBY] Match isPlaying=%d\n", (int)match->isPlaying());
            CHECK(match->isPlaying());
        }
    }

    printf("[P3] === FIN SÉQUENCE LOBBY ===\n");
}
