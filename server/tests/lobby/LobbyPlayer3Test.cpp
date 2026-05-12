#include "LobbyPlayer3Test.hpp"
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

    // ─── ÉTAPE 1 : Attendre que P1 crée le lobby ──────────────────────────
    int mID = -1;
    p3Poll(100, 50, [&]() {
        mID = sharedMatchID.load();
        return mID != -1;
    });

    if (mID == -1) {
        printf("[P3] ERREUR: MatchID non reçu.\n");
        return;
    }
    printf("[P3] Étape 1 – MatchID reçu: %d\n", mID);

    // >>> Vérification serveur
    {
        Match* match = mm->getMatchByMatchID(mID);
        CHECK(match != nullptr);
        if (match) {
            printf("  [P3 LOBBY] Match trouvé: id=%d | Joueurs: %zu\n",
                mID, match->getPlayers().size());
            CHECK(match->isWaiting());
        }
    }

    // ─── ÉTAPE 2 : Rejoindre le lobby ─────────────────────────────────────
    json joinLobby = {
        {"mainID", 2}, {"subID", 3},
        {"clientID", Player3Context::id},
        {"data", { {"matchID", mID}, {"username", "player_test_3"} }}
    };
    Player3Context::c->send(Player3Context::h, joinLobby.dump(), websocketpp::frame::opcode::text);

    p3Poll(20, 50, [&]() {
        return Player3Context::lastResponse.contains("subID") &&
               Player3Context::lastResponse["subID"].get<int>() == 3 &&
               Player3Context::lastResponse.contains("erreur") &&
               !Player3Context::lastResponse["erreur"].get<bool>();
    });
    printf("[P3] Étape 2 – A rejoint le Lobby %d\n", mID);

    // ─── ÉTAPE 3 : Attendre ET_READY de P1 ────────────────────────────────
    p3Poll(60, 50, [&]() {
        json event = Player3Context::findEvent(Codes::EventType::ET_READY);
        return !event.empty() &&
               event["data"]["payload"]["clientID"].get<int>() != Player3Context::id;
    });
    printf("[P3] Étape 3 – Joueur 1 est prêt\n");

    // ─── ÉTAPE 4 : P3 se marque prêt avec classe LUCKY ────────────────────
    json p3Ready = {
        {"mainID", 2}, {"subID", 4},
        {"clientID", Player3Context::id},
        {"data", { {"matchID", mID}, {"classID", Codes::PlayerClass::THIEF} }}
    };
    Player3Context::c->send(Player3Context::h, p3Ready.dump(), websocketpp::frame::opcode::text);

    bool eventReadyP3 = p3Poll(30, 50, [&]() {
        json event = Player3Context::findEvent(Codes::EventType::ET_READY);
        return !event.empty() &&
               event["data"]["payload"]["clientID"].get<int>() == Player3Context::id;
    });
    printf("[P3] Étape 4 – Événement ET_READY reçu pour P3 (ok=%d)\n", (int)eventReadyP3);

    // ─── ÉTAPE 5 : P3 envoie Start ────────────────────────────────────────
    json startMsg = {
        {"mainID", 2}, {"subID", 5},
        {"clientID", Player3Context::id},
        {"data", { {"matchID", mID} }}
    };
    Player3Context::c->send(Player3Context::h, startMsg.dump(), websocketpp::frame::opcode::text);

    p3Poll(100, 50, [&]() {
        json event = Player3Context::findEvent(Codes::EventType::TURN_CHANGED);
        return !event.empty();
    });

    // Attendre que la partie démarre vraiment
    for (int i = 0; i < 60; i++) {
        Player3Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        Match* m = mm->getMatchByMatchID(mID);
        if (m && m->isPlaying()) break;
    }

    // >>> Vérification serveur finale
    {
        Match* match = mm->getMatchByMatchID(mID);
        if (match) {
            printf("  [P3 LOBBY] Match isPlaying=%d\n", (int)match->isPlaying());
            CHECK(match->isPlaying());
            CHECK(match->getCurrentPlayerID() != -1);
            printf("  [SERVEUR] isPlaying=%d | currentPlayerID=%d\n",
                (int)match->isPlaying(), match->getCurrentPlayerID());
        }
    }

    printf("[P3] === FIN SÉQUENCE LOBBY ===\n");
}
