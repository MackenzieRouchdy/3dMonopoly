#include <UnitTest++/UnitTest++.h>

#include "Player1Context.hpp"
#include "Player2Context.hpp"
#include "Player3Context.hpp"

#include "MatchManager.hpp"
#include "Match.hpp"
#include "GameState.hpp"
#include "IPlayer.hpp"
#include "Code.hpp"
#include "TestLogger.hpp"

#include <chrono>
#include <functional>
#include <thread>

namespace {

static void pollAllClientsOnce() {
    if (Player1Context::c) Player1Context::c->poll();
    if (Player2Context::c) Player2Context::c->poll();
    if (Player3Context::c) Player3Context::c->poll();
}

static bool waitUntil(int maxTries, int msPerTry, std::function<bool()> condition) {
    for (int i = 0; i < maxTries; i++) {
        pollAllClientsOnce();

        if (condition()) {
            return true;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(msPerTry));
    }

    return false;
}

static void waitServerSmallDelay() {
    for (int i = 0; i < 10; i++) {
        pollAllClientsOnce();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

static void sendP1(const json& msg) {
    Player1Context::c->send(
        Player1Context::h,
        msg.dump(),
        websocketpp::frame::opcode::text
    );

    waitServerSmallDelay();
}

static void sendP2(const json& msg) {
    Player2Context::c->send(
        Player2Context::h,
        msg.dump(),
        websocketpp::frame::opcode::text
    );

    waitServerSmallDelay();
}

static void sendP3(const json& msg) {
    Player3Context::c->send(
        Player3Context::h,
        msg.dump(),
        websocketpp::frame::opcode::text
    );

    waitServerSmallDelay();
}

static void createLobbyP1() {
    json msg = {
        {"mainID", 2},
        {"subID", 1},
        {"clientID", Player1Context::id},
        {"data", {
            {"username", "player_test_1"},
            {"mapID", 1},
            {"moneyStart", 1500},
            {"numberTurn", 50}
        }}
    };

    sendP1(msg);
}

static void joinLobbyP2(int matchID) {
    json msg = {
        {"mainID", 2},
        {"subID", 3},
        {"clientID", Player2Context::id},
        {"data", {
            {"username", "player_test_2"},
            {"matchID", matchID}
        }}
    };

    sendP2(msg);
}

static void joinLobbyP3(int matchID) {
    json msg = {
        {"mainID", 2},
        {"subID", 3},
        {"clientID", Player3Context::id},
        {"data", {
            {"username", "player_test_3"},
            {"matchID", matchID}
        }}
    };

    sendP3(msg);
}

static void readyP1(int matchID) {
    json msg = {
        {"mainID", 2},
        {"subID", 4},
        {"clientID", Player1Context::id},
        {"data", {
            {"matchID", matchID},
            {"classID", Codes::PlayerClass::GREEDY}
        }}
    };

    sendP1(msg);
}

static void readyP2(int matchID) {
    json msg = {
        {"mainID", 2},
        {"subID", 4},
        {"clientID", Player2Context::id},
        {"data", {
            {"matchID", matchID},
            {"classID", Codes::PlayerClass::LUCKY}
        }}
    };

    sendP2(msg);
}

static void readyP3(int matchID) {
    json msg = {
        {"mainID", 2},
        {"subID", 4},
        {"clientID", Player3Context::id},
        {"data", {
            {"matchID", matchID},
            {"classID", Codes::PlayerClass::THIEF}
        }}
    };

    sendP3(msg);
}

static void startGameP1(int matchID) {
    json msg = {
        {"mainID", 2},
        {"subID", 5},
        {"clientID", Player1Context::id},
        {"data", {
            {"matchID", matchID}
        }}
    };

    sendP1(msg);
}

static void startGameP2(int matchID) {
    json msg = {
        {"mainID", 2},
        {"subID", 5},
        {"clientID", Player2Context::id},
        {"data", {
            {"matchID", matchID}
        }}
    };

    sendP2(msg);
}

static void startGameP3(int matchID) {
    json msg = {
        {"mainID", 2},
        {"subID", 5},
        {"clientID", Player3Context::id},
        {"data", {
            {"matchID", matchID}
        }}
    };

    sendP3(msg);
}

static int findMatchID(MatchManager* mm) {
    for (int id = 1; id <= 100; id++) {
        Match* match = mm->getMatchByMatchID(id);

        if (match && match->hasPlayer(Player1Context::id)) {
            return id;
        }
    }

    return -1;
}

} // namespace

SUITE(ThreadedLobbySuite) {

    TEST(Test_Threaded_Lobby_Creation_And_Start) {
        TLOG("\n--- DÉBUT DU TEST LOBBY DÉTERMINISTE ---\n");
        TLOG("--- P1=GREEDY | P2=LUCKY | P3=THIEF ---\n\n");

        MatchManager* mm = MatchManager::getInstance();

        // ============================================================
        // 1. Création du lobby par P1
        // ============================================================

        TLOG("[P1] === CRÉATION DU LOBBY (clientID=%d) ===\n", Player1Context::id);

        createLobbyP1();

        int matchID = -1;

        bool lobbyCreated = waitUntil(100, 20, [&]() {
            matchID = findMatchID(mm);
            return matchID != -1;
        });

        CHECK(lobbyCreated);
        CHECK(matchID != -1);

        if (!lobbyCreated || matchID == -1) {
            TLOG("[LOBBY] ERREUR: impossible de trouver le match créé par P1.\n");
            return;
        }

        Match* match = mm->getMatchByMatchID(matchID);

        CHECK(match != nullptr);

        if (!match) {
            TLOG("[LOBBY] ERREUR: match introuvable après création.\n");
            return;
        }

        CHECK(match->hasPlayer(Player1Context::id));
        CHECK(match->isWaiting());

        TLOG("[P1] Étape 1 – Lobby créé, MatchID=%d\n", matchID);
        TLOG("  [SERVEUR] Match id=%d | joueurs=%zu | isWaiting=%d | P1 argent=%d\n\n",
             matchID,
             match->getPlayers().size(),
             match->isWaiting() ? 1 : 0,
             match->getPlayerMoney(Player1Context::id));

        // ============================================================
        // 2. P2 rejoint le lobby
        // ============================================================

        TLOG("[P2] === JOIN LOBBY (clientID=%d) ===\n", Player2Context::id);

        joinLobbyP2(matchID);

        bool p2Joined = waitUntil(100, 20, [&]() {
            Match* m = mm->getMatchByMatchID(matchID);
            return m && m->hasPlayer(Player2Context::id);
        });

        CHECK(p2Joined);

        match = mm->getMatchByMatchID(matchID);
        CHECK(match != nullptr);

        if (!match) {
            TLOG("[LOBBY] ERREUR: match introuvable après join P2.\n");
            return;
        }

        CHECK(match->hasPlayer(Player2Context::id));

        TLOG("[P2] Étape 2 – P2 a rejoint le lobby %d\n", matchID);
        TLOG("  [SERVEUR] Joueurs=%zu | P1=%d | P2=%d\n\n",
             match->getPlayers().size(),
             Player1Context::id,
             Player2Context::id);

        // ============================================================
        // 3. P3 rejoint le lobby
        // ============================================================

        TLOG("[P3] === JOIN LOBBY (clientID=%d) ===\n", Player3Context::id);

        joinLobbyP3(matchID);

        bool p3Joined = waitUntil(100, 20, [&]() {
            Match* m = mm->getMatchByMatchID(matchID);
            return m && m->hasPlayer(Player3Context::id);
        });

        CHECK(p3Joined);

        match = mm->getMatchByMatchID(matchID);
        CHECK(match != nullptr);

        if (!match) {
            TLOG("[LOBBY] ERREUR: match introuvable après join P3.\n");
            return;
        }

        CHECK(match->hasPlayer(Player3Context::id));
        CHECK_EQUAL(3, static_cast<int>(match->getPlayers().size()));

        TLOG("[P3] Étape 3 – P3 a rejoint le lobby %d\n", matchID);
        TLOG("  [SERVEUR] Joueurs=%zu | P1=%d | P2=%d | P3=%d\n\n",
             match->getPlayers().size(),
             Player1Context::id,
             Player2Context::id,
             Player3Context::id);

        // ============================================================
        // 4. Ready P1 / P2 / P3 avec classes
        // ============================================================

        TLOG("[P1] === READY GREEDY ===\n");

        readyP1(matchID);

        bool p1Ready = waitUntil(100, 20, [&]() {
            Match* m = mm->getMatchByMatchID(matchID);

            return m &&
                   m->getGameState().getPlayer(Player1Context::id).getPlayerClass()
                       == Codes::PlayerClass::GREEDY;
        });

        CHECK(p1Ready);
        TLOG("[P1] Étape 4 – P1 ready avec classe GREEDY\n\n");

        TLOG("[P2] === READY LUCKY ===\n");

        readyP2(matchID);

        bool p2Ready = waitUntil(100, 20, [&]() {
            Match* m = mm->getMatchByMatchID(matchID);

            return m &&
                   m->getGameState().getPlayer(Player2Context::id).getPlayerClass()
                       == Codes::PlayerClass::LUCKY;
        });

        CHECK(p2Ready);
        TLOG("[P2] Étape 5 – P2 ready avec classe LUCKY\n\n");

        TLOG("[P3] === READY THIEF ===\n");

        readyP3(matchID);

        bool p3Ready = waitUntil(100, 20, [&]() {
            Match* m = mm->getMatchByMatchID(matchID);

            return m &&
                   m->getGameState().getPlayer(Player3Context::id).getPlayerClass()
                       == Codes::PlayerClass::THIEF;
        });

        CHECK(p3Ready);
        TLOG("[P3] Étape 6 – P3 ready avec classe THIEF\n\n");

        // ============================================================
        // 5. Start game
        // ============================================================
        //
        // On ne teste pas ici l'ordre du premier joueur.
        // Le serveur choisit actuellement currentPlayerID=3.
        // Le rôle de ce test lobby est seulement de vérifier que :
        // - les 3 joueurs sont dans le lobby
        // - les classes sont assignées
        // - la partie démarre côté serveur
        //
        // Le déroulement des tours doit être testé dans ThreadedGameSuite.
        // ============================================================

        TLOG("[P2] === START GAME ===\n");
        startGameP2(matchID);
        TLOG("[P2] Étape 7 – P2 a demandé le démarrage\n\n");

        TLOG("[P3] === START GAME ===\n");
        startGameP3(matchID);
        TLOG("[P3] Étape 8 – P3 a demandé le démarrage\n\n");

        TLOG("[P1] === START GAME ===\n");
        startGameP1(matchID);
        TLOG("[P1] Étape 9 – P1 a demandé le démarrage\n\n");

        bool serverStarted = waitUntil(300, 20, [&]() {
            Match* m = mm->getMatchByMatchID(matchID);
            return m && m->isPlaying();
        });

        CHECK(serverStarted);

        match = mm->getMatchByMatchID(matchID);
        CHECK(match != nullptr);

        if (!match) {
            TLOG("[LOBBY] ERREUR: match introuvable après start.\n");
            return;
        }

        TLOG("--- VÉRIFICATION FINALE (orchestrateur) ---\n");
        TLOG("  [FINAL] matchID=%d | joueurs=%zu | isPlaying=%d | currentPlayerID=%d\n",
             matchID,
             match->getPlayers().size(),
             match->isPlaying() ? 1 : 0,
             match->getCurrentPlayerID());

        TLOG("  [FINAL] P1 classe=GREEDY | P2 classe=LUCKY | P3 classe=THIEF\n");
        TLOG("  [FINAL] P1 argent=%d | P2 argent=%d | P3 argent=%d\n",
             match->getPlayerMoney(Player1Context::id),
             match->getPlayerMoney(Player2Context::id),
             match->getPlayerMoney(Player3Context::id));

        CHECK(match->isPlaying());

        CHECK(match->hasPlayer(Player1Context::id));
        CHECK(match->hasPlayer(Player2Context::id));
        CHECK(match->hasPlayer(Player3Context::id));

        CHECK_EQUAL(
            Codes::PlayerClass::GREEDY,
            match->getGameState().getPlayer(Player1Context::id).getPlayerClass()
        );

        CHECK_EQUAL(
            Codes::PlayerClass::LUCKY,
            match->getGameState().getPlayer(Player2Context::id).getPlayerClass()
        );

        CHECK_EQUAL(
            Codes::PlayerClass::THIEF,
            match->getGameState().getPlayer(Player3Context::id).getPlayerClass()
        );

        CHECK_EQUAL(1500, match->getPlayerMoney(Player1Context::id));
        CHECK_EQUAL(1500, match->getPlayerMoney(Player2Context::id));
        CHECK_EQUAL(1500, match->getPlayerMoney(Player3Context::id));

        TLOG("  [FINAL] Partie démarrée côté serveur.\n");
        TLOG("  [FINAL] Premier joueur réel côté serveur : %d\n",
             match->getCurrentPlayerID());

        TLOG("--- FIN DU TEST LOBBY ---\n");
    }
}
