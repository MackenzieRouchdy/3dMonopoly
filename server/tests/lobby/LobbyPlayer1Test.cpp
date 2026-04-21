#include "LobbyPlayer1Test.hpp"
#include "Player1Context.hpp"
#include "Match.hpp"
#include "GameState.hpp"
#include "Player.hpp"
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

    // ─── ÉTAPE 1 : Créer le lobby ──────────────────────────────────────────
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
    p1Poll(20, 50, [&]() {
        if (Player1Context::lastResponse.contains("data") &&
            Player1Context::lastResponse["data"].contains("matchID")) {
            mID = Player1Context::lastResponse["data"]["matchID"];
            sharedMatchID.store(mID);
            return true;
        }
        return false;
    });

    printf("[P1] Étape 1 – Lobby créé, MatchID=%d\n", mID);

    // >>> Vérification serveur après CREATE LOBBY
    {
        Match* match = mm->getMatchByMatchID(mID);
        CHECK(match != nullptr);
        if (match) {
            const GameState& gs = match->getGameState();
            CHECK_EQUAL(1, gs.getPlayerCount());
            CHECK(match->isWaiting());
            CHECK(match->hasPlayer(Player1Context::id));
            const Player& p1 = gs.getPlayer(Player1Context::id);
            CHECK_EQUAL(1500, p1.getMoney());
            CHECK(!p1.checkIsReady());
            printf("  [SERVEUR] Match id=%d | joueurs=%d | isWaiting=%d | P1 argent=%d | P1 prêt=%d\n",
                mID, gs.getPlayerCount(), (int)match->isWaiting(),
                p1.getMoney(), (int)p1.checkIsReady());
        }
    }

    // ─── ÉTAPE 2 : Attendre que P2 rejoigne ───────────────────────────────
    p1Poll(60, 50, [&]() {
        json event = Player1Context::findEvent(Codes::EventType::LOBBY_PLAYER_JOINED);
        return !event.empty() && event["data"]["payload"]["clientID"].get<int>() != Player1Context::id;
    });
    printf("[P1] Étape 2 – Joueur 2 a rejoint\n");

    // >>> Vérification serveur : 2 joueurs, aucun prêt
    {
        Match* match = mm->getMatchByMatchID(mID);
        if (match) {
            const GameState& gs = match->getGameState();
            CHECK_EQUAL(2, gs.getPlayerCount());
            printf("  [SERVEUR] Nombre de joueurs dans le match: %d\n", gs.getPlayerCount());
            for (const Player& p : gs.getPlayers()) {
                printf("  [SERVEUR] Joueur clientID=%d | nom=%s | argent=%d | prêt=%d\n",
                    p.getId(), p.playerName.c_str(), p.getMoney(), (int)p.checkIsReady());
                CHECK_EQUAL(1500, p.getMoney());
                CHECK(!p.checkIsReady());
            }
        }
    }

    // ─── ÉTAPE 3 : P1 se marque prêt ──────────────────────────────────────
    json p1Ready = {
        {"mainID", 2}, {"subID", 4},
        {"clientID", Player1Context::id},
        {"data", { {"matchID", mID} }}
    };
    Player1Context::c->send(Player1Context::h, p1Ready.dump(), websocketpp::frame::opcode::text);

    // Attendre l'ACK serveur (subID=4, erreur=false)
    bool ackReady = p1Poll(30, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 4 &&
               Player1Context::lastResponse.contains("erreur") &&
               !Player1Context::lastResponse["erreur"].get<bool>();
    });
    printf("[P1] Étape 3 – Marqué comme prêt (ack=%d)\n", (int)ackReady);

    // >>> Vérification serveur : P1 est prêt
    // NOTE: on vérifie uniquement P1 ici — P2 n'a pas encore voté
    {
        Match* match = mm->getMatchByMatchID(mID);
        if (match && match->isWaiting()) { // seulement si la partie n'a pas encore démarré
            const GameState& gs = match->getGameState();
            const Player& p1 = gs.getPlayer(Player1Context::id);
            CHECK(p1.checkIsReady());
            printf("  [SERVEUR] P1 (clientID=%d) prêt=%d\n", Player1Context::id, (int)p1.checkIsReady());
        }
    }

    // ─── ÉTAPE 4 : Attendre que P2 soit prêt ──────────────────────────────
    p1Poll(60, 50, [&]() {
        json event = Player1Context::findEvent(Codes::EventType::ET_READY);
        return !event.empty() && event["data"]["payload"]["clientID"].get<int>() != Player1Context::id;
    });
    printf("[P1] Étape 4 – Joueur 2 est prêt\n");

    // >>> Vérification serveur : les deux joueurs étaient prêts AVANT le démarrage
    // nextTurn() remet ready=false, donc on vérifie seulement si la partie est encore en attente
    {
        Match* match = mm->getMatchByMatchID(mID);
        if (match && match->isWaiting()) {
            const GameState& gs = match->getGameState();
            printf("  [SERVEUR] Vérification prêt avant démarrage :\n");
            for (const Player& p : gs.getPlayers()) {
                printf("  [SERVEUR] Joueur clientID=%d | prêt=%d\n", p.getId(), (int)p.checkIsReady());
                CHECK(p.checkIsReady());
            }
        } else {
            printf("  [INFO] Partie déjà démarrée avant vérification — ready reset par nextTurn() (normal)\n");
        }
    }

    // ─── ÉTAPE 5 : Lancer la partie ───────────────────────────────────────
    json startMsg = {
        {"mainID", 2}, {"subID", 5},
        {"clientID", Player1Context::id},
        {"data", { {"matchID", mID} }}
    };
    Player1Context::c->send(Player1Context::h, startMsg.dump(), websocketpp::frame::opcode::text);
    p1Poll(30, 50, [&]() {
        json event = Player1Context::findEvent(Codes::EventType::TURN_CHANGED);
        return !event.empty();
    });

    // >>> Vérification serveur après START
    {
        Match* match = mm->getMatchByMatchID(mID);
        if (match) {
            const GameState& gs = match->getGameState();
            CHECK(match->isPlaying());
            CHECK(gs.getCurrentPlayerID() != -1);
            // Après nextTurn(), les joueurs ne sont plus marqués "prêt" (reset normal)
            printf("  [SERVEUR] isPlaying=%d | currentPlayerID=%d | phase=%d\n",
                (int)match->isPlaying(), gs.getCurrentPlayerID(), (int)gs.getTurnPhase());
        }
    }

    printf("[P1] === FIN SÉQUENCE LOBBY ===\n");
}
