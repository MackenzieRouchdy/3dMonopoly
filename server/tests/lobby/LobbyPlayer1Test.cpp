#include "LobbyPlayer1Test.hpp"
#include "Player1Context.hpp"
#include "Player2Context.hpp"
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

static bool p1Poll(int maxTries, int msPerTry, std::function<bool()> condition) {
    for (int i = 0; i < maxTries; i++) {
        Player1Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(msPerTry));
        if (condition()) return true;
    }
    return false;
}

void runPlayer1LobbySequence(std::atomic<int>& sharedMatchID, MatchManager* mm) {
    if (Player1Context::id == -1 || !Player1Context::c) {
        printf("[P1] ERREUR: non connecté.\n");
        return;
    }
    printf("\n[P1] === DEBUT SÉQUENCE LOBBY (clientID=%d) ===\n", Player1Context::id);

    json createLobby = {
        {"mainID", 2}, {"subID", 1},
        {"clientID", Player1Context::id},
        {"data", {
            {"username", "player_test_1"},
            {"mapID", 1},
            {"numberTurn", 50},
            {"moneyStart", 1500}
        }}
    };
    Player1Context::c->send(Player1Context::h, createLobby.dump(), websocketpp::frame::opcode::text);

    int mID = -1;
    bool lobbyCreated = p1Poll(30, 50, [&]() {
        if (Player1Context::lastResponse.contains("data") &&
            Player1Context::lastResponse["data"].contains("matchID")) {
            mID = Player1Context::lastResponse["data"]["matchID"].get<int>();
            sharedMatchID.store(mID);
            return true;
        }
        return false;
    });

    CHECK(lobbyCreated);
    CHECK(mID != -1);
    printf("[P1] Étape 1 – Lobby créé, MatchID=%d\n", mID);

    {
        Match* match = mm->getMatchByMatchID(mID);
        CHECK(match != nullptr);
        if (match) {
            CHECK(match->isWaiting());
            CHECK_EQUAL(1, (int)match->getPlayers().size());
            CHECK(match->hasPlayer(Player1Context::id));
            CHECK_EQUAL(1500, match->getPlayerMoney(Player1Context::id));
            printf("  [SERVEUR] Match id=%d | joueurs=%zu | isWaiting=%d | P1 argent=%d\n",
                mID, match->getPlayers().size(), (int)match->isWaiting(),
                match->getPlayerMoney(Player1Context::id));
        }
    }

    bool p2Event = p1Poll(80, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->hasPlayer(Player2Context::id);
    });
    CHECK(p2Event);
    printf("[P1] Étape 2 – Joueur 2 a rejoint\n");

    bool p3Event = p1Poll(80, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->hasPlayer(Player3Context::id);
    });
    CHECK(p3Event);
    printf("[P1] Étape 2b – Joueur 3 a rejoint\n");

    {
        Match* match = mm->getMatchByMatchID(mID);
        CHECK(match != nullptr);
        if (match) {
            CHECK_EQUAL(3, (int)match->getPlayers().size());
            printf("  [SERVEUR] Nombre de joueurs dans le match: %zu\n", match->getPlayers().size());
        }
    }

    json p1Ready = {
        {"mainID", 2}, {"subID", 4},
        {"clientID", Player1Context::id},
        {"data", { {"matchID", mID}, {"classID", Codes::PlayerClass::GREEDY} }}
    };
    Player1Context::c->send(Player1Context::h, p1Ready.dump(), websocketpp::frame::opcode::text);

    bool eventReadyP1 = p1Poll(40, 50, [&]() {
        json event = Player1Context::findEvent(Codes::EventType::ET_READY);
        return !event.empty() && event["data"]["payload"]["clientID"].get<int>() == Player1Context::id;
    });
    CHECK(eventReadyP1);
    printf("[P1] Étape 3 – P1 ready avec classe GREEDY\n");

    bool eventReadyP2 = p1Poll(80, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->isPlayerReady(Player2Context::id);
    });
    CHECK(eventReadyP2);
    printf("[P1] Étape 4 – P2 ready reçu\n");

    bool eventReadyP3 = p1Poll(80, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->isPlayerReady(Player3Context::id);
    });
    CHECK(eventReadyP3);
    printf("[P1] Étape 4b – P3 ready reçu\n");

    json startMsg = {
        {"mainID", 2}, {"subID", 5},
        {"clientID", Player1Context::id},
        {"data", { {"matchID", mID} }}
    };
    Player1Context::c->send(Player1Context::h, startMsg.dump(), websocketpp::frame::opcode::text);

    bool started = p1Poll(60, 50, [&]() {
        Match* match = mm->getMatchByMatchID(mID);
        return match && match->isPlaying() && match->getCurrentPlayerID() != -1;
    });
    CHECK(started);

    {
        Match* match = mm->getMatchByMatchID(mID);
        CHECK(match != nullptr);
        if (match) {
            CHECK(match->isPlaying());
            CHECK_EQUAL(Codes::PlayerClass::GREEDY, match->getGameState().getPlayer(Player1Context::id).getPlayerClass());
            CHECK_EQUAL(Codes::PlayerClass::LUCKY,  match->getGameState().getPlayer(Player2Context::id).getPlayerClass());
            CHECK_EQUAL(Codes::PlayerClass::THIEF,  match->getGameState().getPlayer(Player3Context::id).getPlayerClass());
            printf("  [SERVEUR] isPlaying=%d | currentPlayerID=%d | P1=GREEDY | P2=LUCKY | P3=THIEF\n",
                (int)match->isPlaying(), match->getCurrentPlayerID());
        }
    }

    printf("[P1] === FIN SÉQUENCE LOBBY ===\n");
}
