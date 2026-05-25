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
#include "StatePlaying.hpp"
#include "Code.hpp"
#include "CmdRollDice.hpp"
#include "TestLogger.hpp"

#include <thread>
#include <chrono>
#include <functional>

namespace {

static void pollAllClients() {
    if (Player1Context::c) Player1Context::c->poll();
    if (Player2Context::c) Player2Context::c->poll();
    if (Player3Context::c) Player3Context::c->poll();
}

static bool waitUntil(int maxTries, int msPerTry, std::function<bool()> condition) {
    for (int i = 0; i < maxTries; i++) {
        pollAllClients();

        if (condition()) {
            return true;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(msPerTry));
    }

    return false;
}

static void waitServerSmallDelay() {
    for (int i = 0; i < 10; i++) {
        pollAllClients();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

static int findPlayingMatchID(MatchManager* mm) {
    for (int id = 1; id <= 100; id++) {
        Match* match = mm->getMatchByMatchID(id);

        if (match &&
            match->isPlaying() &&
            match->hasPlayer(Player1Context::id) &&
            match->hasPlayer(Player2Context::id) &&
            match->hasPlayer(Player3Context::id)) {
            return id;
        }
    }

    return -1;
}

static const char* playerLabel(int playerID) {
    if (playerID == Player1Context::id) return "P1";
    if (playerID == Player2Context::id) return "P2";
    if (playerID == Player3Context::id) return "P3";
    return "PX";
}

static bool isPlayablePhase(Match* match) {
    return match->getTurnPhase() == GameState::TurnPhase::BEFORE_ROLL ||
           match->getTurnPhase() == GameState::TurnPhase::JAIL_CHOICE;
}

static bool waitCurrentPlayer(MatchManager* mm, int matchID, int expectedPlayerID) {
    return waitUntil(300, 20, [&]() {
        Match* match = mm->getMatchByMatchID(matchID);

        if (!match) {
            return false;
        }

        return match->getCurrentPlayerID() == expectedPlayerID &&
               isPlayablePhase(match);
    });
}

static int waitNextPlayerAfter(MatchManager* mm, int matchID, int previousPlayerID) {
    int nextID = -1;

    bool found = waitUntil(300, 20, [&]() {
        Match* match = mm->getMatchByMatchID(matchID);

        if (!match) {
            return false;
        }

        int current = match->getCurrentPlayerID();

        if (current != previousPlayerID && isPlayablePhase(match)) {
            nextID = current;
            return true;
        }

        return false;
    });

    CHECK(found);
    return nextID;
}

static void sendMessageToPlayer(int clientID, const json& msg) {
    if (clientID == Player1Context::id) {
        Player1Context::c->send(
            Player1Context::h,
            msg.dump(),
            websocketpp::frame::opcode::text
        );
    } else if (clientID == Player2Context::id) {
        Player2Context::c->send(
            Player2Context::h,
            msg.dump(),
            websocketpp::frame::opcode::text
        );
    } else if (clientID == Player3Context::id) {
        Player3Context::c->send(
            Player3Context::h,
            msg.dump(),
            websocketpp::frame::opcode::text
        );
    }

    waitServerSmallDelay();
}

static void sendRollDice(int clientID) {
    json msg = {
        {"mainID", 3},
        {"subID", 1},
        {"clientID", clientID},
        {"data", json::object()}
    };

    sendMessageToPlayer(clientID, msg);
}

static void sendPayJail(int clientID) {
    json msg = {
        {"mainID", 3},
        {"subID", 2},
        {"clientID", clientID},
        {"data", {
            {"method", "pay"}
        }}
    };

    sendMessageToPlayer(clientID, msg);
}

static void sendUseCard(int clientID, int cardID) {
    json msg = {
        {"mainID", 3},
        {"subID", 3},
        {"clientID", clientID},
        {"data", {
            {"cardID", cardID}
        }}
    };

    sendMessageToPlayer(clientID, msg);
}

static void sendBuyProperty(int clientID, int propertyID) {
    json msg = {
        {"mainID", 3},
        {"subID", 4},
        {"clientID", clientID},
        {"data", {
            {"propertyID", propertyID}
        }}
    };

    sendMessageToPlayer(clientID, msg);
}

static void sendBuyHouse(int clientID, int propertyID, int totalHouses) {
    json msg = {
        {"mainID", 3},
        {"subID", 5},
        {"clientID", clientID},
        {"data", {
            {"propertyID", propertyID},
            {"totalHouses", totalHouses}
        }}
    };

    sendMessageToPlayer(clientID, msg);
}

static void sendEndTurn(int clientID) {
    json msg = {
        {"mainID", 3},
        {"subID", 6},
        {"clientID", clientID},
        {"data", json::object()}
    };

    sendMessageToPlayer(clientID, msg);
}

static void sendReadyNextTurn(int clientID) {
    json msg = {
        {"mainID", 3},
        {"subID", 7},
        {"clientID", clientID},
        {"data", json::object()}
    };

    sendMessageToPlayer(clientID, msg);
}

static void readyAllPlayers() {
    sendReadyNextTurn(Player1Context::id);
    sendReadyNextTurn(Player2Context::id);
    sendReadyNextTurn(Player3Context::id);
}

static void finishTurn(int clientID) {
    sendEndTurn(clientID);
    readyAllPlayers();
}

static void forceDice(int clientID, int d1, int d2) {
    Monopoly::Game::CmdRollDice::setForcedDice(clientID, d1, d2);
}

} // namespace

SUITE(ThreadedGameSuite) {

    TEST(Test_Complete_Game_Simulation) {
        TLOG("\n\n════════════════════════════════════════════════════════════\n");
        TLOG("     SIMULATION COMPLETE - FAILLITE FINALE\n");
        TLOG("     Ordre dynamique selon currentPlayerID serveur\n");
        TLOG("════════════════════════════════════════════════════════════\n\n");

        MatchManager* mm = MatchManager::getInstance();

        int matchID = findPlayingMatchID(mm);

        CHECK(matchID != -1);

        if (matchID == -1) {
            TLOG("[GAME] ERREUR: aucun match en cours trouvé.\n");
            return;
        }

        Match* match = mm->getMatchByMatchID(matchID);

        CHECK(match != nullptr);

        if (!match) {
            TLOG("[GAME] ERREUR: match introuvable.\n");
            return;
        }

        CHECK(match->isPlaying());

        bool isStatePlaying =
            dynamic_cast<StatePlaying*>(&match->getState()) != nullptr;

        CHECK(isStatePlaying);

        if (!isStatePlaying) {
            TLOG("[GAME] ERREUR: le match n'est pas en StatePlaying.\n");
            return;
        }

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

        int A = match->getCurrentPlayerID();
        int B = -1;
        int C = -1;

        TLOG("[GAME] Match id=%d trouvé.\n", matchID);
        TLOG("[GAME] Premier joueur réel : %s(%d)\n", playerLabel(A), A);
        TLOG("[GAME] Classes vérifiées.\n\n");

        // ============================================================
        // TOUR 1 - A achète propriété 9
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, A));

        TLOG("\n[%s] TOUR 1 - achat propriété 9\n", playerLabel(A));

        int moneyBeforeA = match->getPlayerMoney(A);

        forceDice(A, 3, 6);
        sendRollDice(A);

        CHECK_EQUAL(9, match->getPlayerPosition(A));

        sendBuyProperty(A, 9);

        CHECK_EQUAL(A, match->getPropertyOwner(9));
        CHECK(match->getPlayerMoney(A) < moneyBeforeA);

        TLOG("[%s] case 9 achetée | argent %d -> %d\n",
             playerLabel(A),
             moneyBeforeA,
             match->getPlayerMoney(A));

        finishTurn(A);

        B = waitNextPlayerAfter(mm, matchID, A);

        TLOG("[GAME] Joueur suivant réel après %s : %s(%d)\n",
             playerLabel(A),
             playerLabel(B),
             B);

        // ============================================================
        // TOUR 2 - B achète propriété 6
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, B));

        TLOG("\n[%s] TOUR 2 - achat propriété 6\n", playerLabel(B));

        int moneyBeforeB = match->getPlayerMoney(B);

        forceDice(B, 1, 5);
        sendRollDice(B);

        CHECK_EQUAL(6, match->getPlayerPosition(B));

        sendBuyProperty(B, 6);

        CHECK_EQUAL(B, match->getPropertyOwner(6));
        CHECK(match->getPlayerMoney(B) < moneyBeforeB);

        TLOG("[%s] case 6 achetée | argent %d -> %d\n",
             playerLabel(B),
             moneyBeforeB,
             match->getPlayerMoney(B));

        finishTurn(B);

        C = waitNextPlayerAfter(mm, matchID, B);

        TLOG("[GAME] Joueur suivant réel après %s : %s(%d)\n",
             playerLabel(B),
             playerLabel(C),
             C);

        CHECK(C != A);
        CHECK(C != B);

        TLOG("[GAME] Ordre réel détecté : %s(%d) -> %s(%d) -> %s(%d)\n",
             playerLabel(A), A,
             playerLabel(B), B,
             playerLabel(C), C);

        // ============================================================
        // TOUR 3 - C taxe puis carte sortie prison
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, C));

        TLOG("\n[%s] TOUR 3 - taxe + carte sortie prison\n", playerLabel(C));

        int moneyBeforeC = match->getPlayerMoney(C);

        forceDice(C, 2, 2);
        sendRollDice(C);

        CHECK_EQUAL(4, match->getPlayerPosition(C));
        CHECK(match->getPlayerMoney(C) < moneyBeforeC);

        Match::setForcedCard(103);

        forceDice(C, 1, 2);
        sendRollDice(C);

        CHECK_EQUAL(7, match->getPlayerPosition(C));
        CHECK(match->playerHasCard(C, 103));

        TLOG("[%s] taxe payée puis carte 103 stockée.\n", playerLabel(C));

        finishTurn(C);

        // ============================================================
        // TOUR 4 - A achète gare 15 puis rue 37
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, A));

        TLOG("\n[%s] TOUR 4 - achat gare 15 puis rue 37\n", playerLabel(A));

        forceDice(A, 3, 3);
        sendRollDice(A);

        CHECK_EQUAL(15, match->getPlayerPosition(A));

        sendBuyProperty(A, 15);

        CHECK_EQUAL(A, match->getPropertyOwner(15));

        forceDice(A, 6, 6);
        sendRollDice(A);

        CHECK_EQUAL(27, match->getPlayerPosition(A));

        forceDice(A, 4, 6);
        sendRollDice(A);

        CHECK_EQUAL(37, match->getPlayerPosition(A));

        sendBuyProperty(A, 37);

        CHECK_EQUAL(A, match->getPropertyOwner(37));

        TLOG("[%s] gare 15 et rue 37 achetées.\n", playerLabel(A));

        finishTurn(A);

        // ============================================================
        // TOUR 5 - B achète utility 12 puis carte
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, B));

        TLOG("\n[%s] TOUR 5 - achat utility 12 + carte\n", playerLabel(B));

        forceDice(B, 3, 3);
        sendRollDice(B);

        CHECK_EQUAL(12, match->getPlayerPosition(B));

        sendBuyProperty(B, 12);

        CHECK_EQUAL(B, match->getPropertyOwner(12));

        Match::setForcedCard(201);

        forceDice(B, 1, 4);
        sendRollDice(B);

        CHECK_EQUAL(17, match->getPlayerPosition(B));

        TLOG("[%s] utility 12 achetée et carte 201 appliquée.\n", playerLabel(B));

        finishTurn(B);

        // ============================================================
        // TOUR 6 - C passe sur utility 12 de B
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, C));

        TLOG("\n[%s] TOUR 6 - passage sur utility 12\n", playerLabel(C));

        moneyBeforeC = match->getPlayerMoney(C);
        moneyBeforeB = match->getPlayerMoney(B);

        forceDice(C, 1, 4);
        sendRollDice(C);

        CHECK_EQUAL(12, match->getPlayerPosition(C));
        CHECK_EQUAL(B, match->getPropertyOwner(12));

        TLOG("[%s] case 12 atteinte | argent C %d -> %d | argent B %d -> %d\n",
             playerLabel(C),
             moneyBeforeC,
             match->getPlayerMoney(C),
             moneyBeforeB,
             match->getPlayerMoney(B));

        finishTurn(C);

        // ============================================================
        // TOUR 7 - A achète Rue de la Paix 39 puis carte
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, A));

        TLOG("\n[%s] TOUR 7 - achat Rue de la Paix 39\n", playerLabel(A));

        forceDice(A, 1, 1);
        sendRollDice(A);

        CHECK_EQUAL(39, match->getPlayerPosition(A));

        sendBuyProperty(A, 39);

        CHECK_EQUAL(A, match->getPropertyOwner(39));

        Match::setForcedCard(200);

        forceDice(A, 1, 2);
        sendRollDice(A);

        CHECK_EQUAL(2, match->getPlayerPosition(A));

        TLOG("[%s] Rue de la Paix achetée + carte case 2.\n", playerLabel(A));

        finishTurn(A);

        // ============================================================
        // TOUR 8 - B achète utility 28
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, B));

        TLOG("\n[%s] TOUR 8 - achat utility 28\n", playerLabel(B));

        forceDice(B, 5, 6);
        sendRollDice(B);

        CHECK_EQUAL(28, match->getPlayerPosition(B));

        sendBuyProperty(B, 28);

        CHECK_EQUAL(B, match->getPropertyOwner(28));

        TLOG("[%s] utility 28 achetée.\n", playerLabel(B));

        finishTurn(B);

        // ============================================================
        // TOUR 9 - C paie loyer gare 15 à A
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, C));

        TLOG("\n[%s] TOUR 9 - loyer gare 15\n", playerLabel(C));

        moneyBeforeC = match->getPlayerMoney(C);
        moneyBeforeA = match->getPlayerMoney(A);

        forceDice(C, 1, 2);
        sendRollDice(C);

        CHECK_EQUAL(15, match->getPlayerPosition(C));
        CHECK(match->getPlayerMoney(C) < moneyBeforeC);
        CHECK(match->getPlayerMoney(A) > moneyBeforeA);

        TLOG("[%s] loyer gare payé à %s.\n",
             playerLabel(C),
             playerLabel(A));

        finishTurn(C);

        // ============================================================
        // TOUR 10 - A fait trois doubles et part en prison
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, A));

        TLOG("\n[%s] TOUR 10 - trois doubles -> prison\n", playerLabel(A));

        Match::setForcedCard(102);

        forceDice(A, 6, 6);
        sendRollDice(A);

        forceDice(A, 4, 4);
        sendRollDice(A);

        forceDice(A, 3, 3);
        sendRollDice(A);

        CHECK_EQUAL(10, match->getPlayerPosition(A));
        CHECK(match->isPlayerInJail(A));

        TLOG("[%s] envoyé en prison après trois doubles.\n", playerLabel(A));

        finishTurn(A);

        // ============================================================
        // TOUR 11 - B part en prison
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, B));

        TLOG("\n[%s] TOUR 11 - case aller en prison\n", playerLabel(B));

        forceDice(B, 1, 1);
        sendRollDice(B);

        CHECK_EQUAL(10, match->getPlayerPosition(B));
        CHECK(match->isPlayerInJail(B));

        TLOG("[%s] envoyé en prison.\n", playerLabel(B));

        finishTurn(B);

        // ============================================================
        // TOUR 12 - C part en prison
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, C));

        TLOG("\n[%s] TOUR 12 - case aller en prison\n", playerLabel(C));

        forceDice(C, 6, 6);
        sendRollDice(C);

        CHECK_EQUAL(27, match->getPlayerPosition(C));

        forceDice(C, 1, 2);
        sendRollDice(C);

        CHECK_EQUAL(10, match->getPlayerPosition(C));
        CHECK(match->isPlayerInJail(C));

        TLOG("[%s] envoyé en prison depuis la case 30.\n", playerLabel(C));

        finishTurn(C);

        // ============================================================
        // TOUR 13 - A sort de prison puis prépare la construction sur 39
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, A));

        TLOG("\n[%s] TOUR 13 - sortie prison + préparation construction\n", playerLabel(A));

        forceDice(A, 2, 2);
        sendRollDice(A);

        CHECK(!match->isPlayerInJail(A));

        TLOG("[%s] sorti de prison avec un double | position=%d\n",
             playerLabel(A),
             match->getPlayerPosition(A));

        /*
         * Le serveur accepte la construction uniquement pendant une phase
         * où le joueur est sur sa propriété et peut choisir de construire.
         * On prépare donc l'état du test sans modifier le serveur.
         */
        match->addPlayerMoney(A, 2000);
        match->setPlayerPosition(A, 33);

        TLOG("[%s] Préparation test : position forcée à 33, argent=%d\n",
             playerLabel(A),
             match->getPlayerMoney(A));

        forceDice(A, 3, 3);
        sendRollDice(A);

        CHECK_EQUAL(39, match->getPlayerPosition(A));
        CHECK_EQUAL(A, match->getPropertyOwner(39));

        int moneyBeforeHouses = match->getPlayerMoney(A);

        sendBuyHouse(A, 39, 4);

CHECK_EQUAL(4, match->getPropertyHouseCount(39));
CHECK(match->calculateRent(39) > 1400);

TLOG("[%s] maisons sur 39 : %d | loyer=%d | argent %d -> %d\n",
     playerLabel(A),
     match->getPropertyHouseCount(39),
     match->calculateRent(39),
     moneyBeforeHouses,
     match->getPlayerMoney(A));
        finishTurn(A);

        // ============================================================
        // TOUR 14 - B reste en prison
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, B));

        TLOG("\n[%s] TOUR 14 - reste en prison\n", playerLabel(B));

        forceDice(B, 1, 2);
        sendRollDice(B);

        CHECK(match->isPlayerInJail(B));

        TLOG("[%s] reste en prison.\n", playerLabel(B));

        finishTurn(B);

        // ============================================================
        // TOUR 15 - C utilise carte, arrive sur 39 et fait faillite
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, C));

        TLOG("\n[%s] TOUR 15 - sortie prison + faillite sur 39\n", playerLabel(C));

        CHECK(match->isPlayerInJail(C));
        CHECK(match->playerHasCard(C, 103));

        sendUseCard(C, 103);

        CHECK(!match->isPlayerInJail(C));

        moneyBeforeC = match->getPlayerMoney(C);
        moneyBeforeA = match->getPlayerMoney(A);

        forceDice(C, 5, 5);
        sendRollDice(C);

        CHECK_EQUAL(20, match->getPlayerPosition(C));

        forceDice(C, 6, 6);
        sendRollDice(C);

        CHECK_EQUAL(32, match->getPlayerPosition(C));

        forceDice(C, 3, 4);
        sendRollDice(C);

        CHECK_EQUAL(39, match->getPlayerPosition(C));

        TLOG("[%s] arrive sur 39 | argent C %d -> %d | argent A %d -> %d\n",
             playerLabel(C),
             moneyBeforeC,
             match->getPlayerMoney(C),
             moneyBeforeA,
             match->getPlayerMoney(A));

        CHECK(match->getGameState().getPlayer(C).isBankrupt());
        CHECK(!match->isPlayerActive(C));

        TLOG("[%s] faillite confirmée.\n", playerLabel(C));

        finishTurn(C);

        // ============================================================
        // TOUR 16 - A tour neutre
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, A));

        TLOG("\n[%s] TOUR 16 - tour neutre\n", playerLabel(A));

        forceDice(A, 2, 3);
        sendRollDice(A);

        TLOG("[%s] position=%d | argent=%d\n",
             playerLabel(A),
             match->getPlayerPosition(A),
             match->getPlayerMoney(A));

        finishTurn(A);

        // ============================================================
        // TOUR 17 - B paie la prison, arrive sur 39 et fait faillite
        // ============================================================

        CHECK(waitCurrentPlayer(mm, matchID, B));

        TLOG("\n[%s] TOUR 17 - sortie prison + faillite sur 39\n", playerLabel(B));

        CHECK(match->isPlayerInJail(B));

        sendPayJail(B);

        CHECK(!match->isPlayerInJail(B));

        moneyBeforeB = match->getPlayerMoney(B);
        moneyBeforeA = match->getPlayerMoney(A);

        forceDice(B, 5, 5);
        sendRollDice(B);

        CHECK_EQUAL(20, match->getPlayerPosition(B));

        forceDice(B, 6, 6);
        sendRollDice(B);

        CHECK_EQUAL(32, match->getPlayerPosition(B));

        forceDice(B, 3, 4);
        sendRollDice(B);

        CHECK_EQUAL(39, match->getPlayerPosition(B));

        TLOG("[%s] arrive sur 39 | argent B %d -> %d | argent A %d -> %d\n",
             playerLabel(B),
             moneyBeforeB,
             match->getPlayerMoney(B),
             moneyBeforeA,
             match->getPlayerMoney(A));

        CHECK(match->getGameState().getPlayer(B).isBankrupt());
        CHECK(!match->isPlayerActive(B));

        TLOG("[%s] faillite confirmée.\n", playerLabel(B));

        // ============================================================
        // Vérification finale complète
        // ============================================================

        TLOG("\n════════════════════════════════════════════════════════════\n");
        TLOG("     VERIFICATION FINALE COMPLETE\n");
        TLOG("════════════════════════════════════════════════════════════\n");

        match = mm->getMatchByMatchID(matchID);

        CHECK(match != nullptr);

        if (!match) {
            TLOG("[FINAL] ERREUR: match introuvable.\n");
            return;
        }

        bool aBankrupt = match->getGameState().getPlayer(A).isBankrupt();
        bool bBankrupt = match->getGameState().getPlayer(B).isBankrupt();
        bool cBankrupt = match->getGameState().getPlayer(C).isBankrupt();

        bool aActive = match->isPlayerActive(A);
        bool bActive = match->isPlayerActive(B);
        bool cActive = match->isPlayerActive(C);

        TLOG("[FINAL] %s argent=%d | position=%d | faillite=%s | actif=%s\n",
             playerLabel(A),
             match->getPlayerMoney(A),
             match->getPlayerPosition(A),
             aBankrupt ? "OUI" : "NON",
             aActive ? "OUI" : "NON");

        TLOG("[FINAL] %s argent=%d | position=%d | faillite=%s | actif=%s\n",
             playerLabel(B),
             match->getPlayerMoney(B),
             match->getPlayerPosition(B),
             bBankrupt ? "OUI" : "NON",
             bActive ? "OUI" : "NON");

        TLOG("[FINAL] %s argent=%d | position=%d | faillite=%s | actif=%s\n",
             playerLabel(C),
             match->getPlayerMoney(C),
             match->getPlayerPosition(C),
             cBankrupt ? "OUI" : "NON",
             cActive ? "OUI" : "NON");

        CHECK(!aBankrupt);
        CHECK(aActive);

        CHECK(bBankrupt);
        CHECK(cBankrupt);

        CHECK(!bActive);
        CHECK(!cActive);

        CHECK(match->isGameFinishedCondition());

        TLOG("[FINAL] Partie terminée : %s\n",
             match->isGameFinishedCondition() ? "OUI" : "NON");

        TLOG("[FINAL] %s gagne la partie.\n", playerLabel(A));

        TLOG("\n[GAME] Simulation complète terminée.\n");
    }
}
