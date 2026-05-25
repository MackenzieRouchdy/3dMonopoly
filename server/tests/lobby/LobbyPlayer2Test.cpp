#include "LobbyPlayer2Test.hpp"
#include "Player1Context.hpp"
#include "Player2Context.hpp"
#include "Match.hpp"
#include "GameState.hpp"
#include "IPlayer.hpp"
#include "Code.hpp"
#include <UnitTest++/UnitTest++.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <functional>

static bool p2Poll(int maxTries, int msPerTry, std::function<bool()> condition) {
    for (int i = 0; i < maxTries; i++) {
        Player2Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(msPerTry));
        if (condition()) return true;
    }
    return false;
}

void runPlayer2LobbySequence(std::atomic<int>& sharedMatchID, MatchManager* mm) {
    if (Player2Context::id == -1 || !Player2Context::c) {
        printf("[P2] ERREUR: non connecté.\n");
        return;
    }
    printf("\n[P2] === DEBUT SÉQUENCE LOBBY (clientID=%d) ===\n", Player2Context::id);

    int mID = -1;
    bool gotMatch = p2Poll(80, 50, [&]() {
        mID = sharedMatchID.load();
        return mID != -1;
    });
    CHECK(gotMatch);
    if (mID == -1) {
        printf("[P2] ERREUR: MatchID non reçu.\n");
        return;
    }
    printf("[P2] Étape 1 – MatchID reçu: %d\n", mID);

    json joinLobby = {
        {"mainID", 2}, {"subID", 3},
        {"clientID", Player2Context::id},
        {"data", { {"matchID", mID}, {"username", "player_test_2"} }}
    };
    Player2Context::c->send(Player2Context::h, joinLobby.dump(), websocketpp::frame::opcode::text);

    bool joined = p2Poll(30, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->hasPlayer(Player2Context::id);
    });
    CHECK(joined);
    printf("[P2] Étape 2 – A rejoint le lobby %d\n", mID);

    {
        Match* match = mm->getMatchByMatchID(mID);
        CHECK(match != nullptr);
        if (match) {
            CHECK(match->isWaiting());
            CHECK(match->hasPlayer(Player2Context::id));
            CHECK_EQUAL(1500, match->getPlayerMoney(Player2Context::id));
            printf("  [SERVEUR] Joueurs dans match=%zu | P2 argent=%d\n",
                match->getPlayers().size(), match->getPlayerMoney(Player2Context::id));
        }
    }

    bool p1Ready = p2Poll(80, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->isPlayerReady(Player1Context::id);
    });
    CHECK(p1Ready);
    printf("[P2] Étape 3 – P1 est prêt\n");

    json p2ReadyMsg = {
        {"mainID", 2}, {"subID", 4},
        {"clientID", Player2Context::id},
        {"data", { {"matchID", mID}, {"classID", Codes::PlayerClass::LUCKY} }}
    };
    Player2Context::c->send(Player2Context::h, p2ReadyMsg.dump(), websocketpp::frame::opcode::text);

    bool readyDone = p2Poll(40, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->isPlayerReady(Player2Context::id);
    });
    CHECK(readyDone);
    printf("[P2] Étape 4 – P2 ready avec classe LUCKY\n");

    json startMsg = {
        {"mainID", 2}, {"subID", 5},
        {"clientID", Player2Context::id},
        {"data", { {"matchID", mID} }}
    };
    Player2Context::c->send(Player2Context::h, startMsg.dump(), websocketpp::frame::opcode::text);

    p2Poll(80, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->isPlaying();
    });

    {
        Match* match = mm->getMatchByMatchID(mID);
        CHECK(match != nullptr);
        if (match) {
            printf("  [P2 LOBBY] Match isPlaying=%d\n", (int)match->isPlaying());
            CHECK(match->isPlaying());
        }
    }

    printf("[P2] === FIN SÉQUENCE LOBBY ===\n");
}
