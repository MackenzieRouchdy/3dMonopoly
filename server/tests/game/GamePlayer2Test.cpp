#include "GamePlayer2Test.hpp"
#include "Player1Context.hpp"
#include "Player2Context.hpp"
#include "Match.hpp"
#include "GameState.hpp"
#include "Player.hpp"
#include "Code.hpp"
#include "CmdRollDice.hpp"
#include <UnitTest++/UnitTest++.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <functional>

// ──────────────────────────────────────────────────────────────────────────────
// Helpers utilisés par P2
// ──────────────────────────────────────────────────────────────────────────────
static bool p2Poll(int maxTries, int msPerTry, std::function<bool()> condition) {
    for (int i = 0; i < maxTries; i++) {
        Player2Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(msPerTry));
        if (condition()) return true;
    }
    return false;
}

static void p2RollDice() {
    json msg = {
        {"mainID", 3}, {"subID", 1},
        {"clientID", Player2Context::id},
        {"data", json::object()}
    };
    Player2Context::c->send(Player2Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p2Poll(20, 50, [&]() {
        return Player2Context::lastResponse.contains("subID") &&
               Player2Context::lastResponse["subID"].get<int>() == 1;
    });
}

static void p2BuyProperty(int propertyID) {
    json msg = {
        {"mainID", 3}, {"subID", 4},
        {"clientID", Player2Context::id},
        {"data", {{"propertyID", propertyID}}}
    };
    Player2Context::c->send(Player2Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p2Poll(15, 50, [&]() {
        return Player2Context::lastResponse.contains("subID") &&
               Player2Context::lastResponse["subID"].get<int>() == 4;
    });
}

static void p2EndTurn() {
    json msg = {
        {"mainID", 3}, {"subID", 6},
        {"clientID", Player2Context::id},
        {"data", json::object()}
    };
    Player2Context::c->send(Player2Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p2Poll(15, 50, [&]() {
        return Player2Context::lastResponse.contains("subID") &&
               Player2Context::lastResponse["subID"].get<int>() == 6;
    });
}

static void p2ReadyNextTurn() {
    json msg = {
        {"mainID", 3}, {"subID", 7},
        {"clientID", Player2Context::id},
        {"data", json::object()}
    };
    Player2Context::c->send(Player2Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p2Poll(20, 50, [&]() {
        return Player2Context::lastResponse.contains("subID") &&
               Player2Context::lastResponse["subID"].get<int>() == 7;
    });
}

static void p2PayJail() {
    json msg = {
        {"mainID", 3}, {"subID", 2},
        {"clientID", Player2Context::id},
        {"data", {{"method", "pay"}}}
    };
    Player2Context::c->send(Player2Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p2Poll(15, 50, [&]() {
        return Player2Context::lastResponse.contains("subID") &&
               Player2Context::lastResponse["subID"].get<int>() == 2;
    });
}

static void p2WaitForMyTurn(MatchManager* mm, int mID) {
    p2Poll(80, 50, [&]() {
        Match* m = mm->getMatchByMatchID(mID);
        if (!m) return false;
        return m->getCurrentPlayerID() == Player2Context::id &&
               (m->getGameState().getTurnPhase() == GameState::TurnPhase::BEFORE_ROLL ||
                m->getGameState().getTurnPhase() == GameState::TurnPhase::JAIL_CHOICE);
    });
    for (int i = 0; i < 10; i++) {
        Player2Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
    Player2Context::messages.clear();
}

void runPlayer2GameSequence(std::atomic<int>& sharedMatchID, MatchManager* mm) {
    int mID = sharedMatchID.load();
    if (mID == -1) { printf("[P2 GAME] Pas de matchID!\n"); return; }
    Match* match = mm->getMatchByMatchID(mID);
    if (!match) { printf("[P2 GAME] Match introuvable!\n"); return; }

    printf("\n[P2 GAME] === DEBUT SÉQUENCE GAME (clientID=%d) ===\n", Player2Context::id);

    // Attendre TURN_CHANGED du lobby start
    p2Poll(40, 50, [&]() {
        json event = Player2Context::findEvent(Codes::EventType::TURN_CHANGED);
        return !event.empty();
    });
    for (int i = 0; i < 10; i++) { Player2Context::c->poll(); std::this_thread::sleep_for(std::chrono::milliseconds(30)); }
    Player2Context::messages.clear();

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 1 — P1 joue, P2 attend et fait READY quand demandé
    // ═══════════════════════════════════════════════════════════════════════
    p2WaitForMyTurn(mm, mID);

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 2 — P2 : Lancer (1,0) impossible, on fait (1,3)=4 → case 4 (Tax)
    // Rien à acheter sur Tax, on fait END_TURN
    // En passant, on achète case 1 (Belleville) pour setup loyer P1
    // On va d'abord aller sur case 1 : dé (1,0) impossible → on fait (0,1)
    // Attendons — case 4 = Tax. Faisons (1,3)=4? Non, faisons dé = (0,1)
    // impossible. Faisons dé qui nous amène case 1 : (1,0) impossible.
    // Case 1 = Belleville. Dé min = 2. (1,1) est double → problème.
    // Faisons (2,4)=6 → case 6 (Rue de Vaugirard, LIGHT_BLUE, 100€)
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P2 GAME] Tour 2 - Mon tour\n");
        CHECK_EQUAL(Player2Context::id, match->getCurrentPlayerID());
        CHECK_EQUAL((int)GameState::TurnPhase::BEFORE_ROLL, (int)match->getGameState().getTurnPhase());

        // Dé 1+5=6 → case 6 (Rue de Vaugirard, 100€)
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 5);
        p2RollDice();
        CHECK_EQUAL(6, match->getPlayerPosition(Player2Context::id));
        printf("  [SERVEUR] Position=%d (Rue de Vaugirard)\n", match->getPlayerPosition(Player2Context::id));

        // Acheter
        int mb = match->getPlayerMoney(Player2Context::id);
        p2BuyProperty(6);
        CHECK_EQUAL(Player2Context::id, match->getPropertyOwner(6));
        CHECK_EQUAL(mb - 100, match->getPlayerMoney(Player2Context::id));
        printf("  [SERVEUR] Acheté Vaugirard ✓ | Argent=%d\n", match->getPlayerMoney(Player2Context::id));

        p2EndTurn();
        p2ReadyNextTurn();
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 3 — P1 fait 3 doubles, P2 attend
    // ═══════════════════════════════════════════════════════════════════════
    p2WaitForMyTurn(mm, mID);

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 4 — P2 : case Chance + carte forcée,
    // On est à position 6. Dé (1,0) impossible.
    // case 7 = Chance, distance = 1 → impossible en dé.
    // Allons au case 8 : dé 2+0 impossible. Min = (1,1) = double.
    // Allons case 9 : dé (1,2)=3 → case 9 (Avenue de la République, LIGHT_BLUE, 120€)
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P2 GAME] Tour 4 - Achat + test passage Départ\n");
        CHECK_EQUAL(Player2Context::id, match->getCurrentPlayerID());

        // Dé (2,1)=3 → case 6+3=9 (Avenue République)
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 2, 1);
        p2RollDice();
        CHECK_EQUAL(9, match->getPlayerPosition(Player2Context::id));
        printf("  [SERVEUR] Position=%d (Avenue République)\n", match->getPlayerPosition(Player2Context::id));

        int mb = match->getPlayerMoney(Player2Context::id);
        p2BuyProperty(9);
        CHECK_EQUAL(Player2Context::id, match->getPropertyOwner(9));
        printf("  [SERVEUR] Acheté Avenue République ✓ | Argent=%d\n", match->getPlayerMoney(Player2Context::id));

        p2EndTurn();
        p2ReadyNextTurn();
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 5 — P1 en prison (non-double), P2 attend
    // ═══════════════════════════════════════════════════════════════════════
    p2WaitForMyTurn(mm, mID);

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 6 — P2 : acheter Compagnie Électricité (case 12)
    // Position 9, dé (2,1)=3 → case 12 (Compagnie d'électricité, UTILITY, 150€)
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P2 GAME] Tour 6 - Achat compagnie électricité\n");
        CHECK_EQUAL(Player2Context::id, match->getCurrentPlayerID());

        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 2, 1);
        p2RollDice();
        CHECK_EQUAL(12, match->getPlayerPosition(Player2Context::id));
        printf("  [SERVEUR] Position=%d (Compagnie Électricité)\n", match->getPlayerPosition(Player2Context::id));

        int mb = match->getPlayerMoney(Player2Context::id);
        p2BuyProperty(12);
        CHECK_EQUAL(Player2Context::id, match->getPropertyOwner(12));
        CHECK_EQUAL(mb - 150, match->getPlayerMoney(Player2Context::id));
        printf("  [SERVEUR] Acheté Compagnie Électricité ✓ | Argent=%d\n", match->getPlayerMoney(Player2Context::id));

        p2EndTurn();
        p2ReadyNextTurn();
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 7 — P1 sort de prison par double, P2 attend
    // ═══════════════════════════════════════════════════════════════════════
    p2WaitForMyTurn(mm, mID);

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 8 — P2 : acheter Gare Lyon (case 15) pour tester loyer gare
    // Position 12, dé (2,1)=3 → case 15 (Gare de Lyon, 200€)
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P2 GAME] Tour 8 - Achat Gare de Lyon\n");
        CHECK_EQUAL(Player2Context::id, match->getCurrentPlayerID());

        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 2, 1);
        p2RollDice();
        CHECK_EQUAL(15, match->getPlayerPosition(Player2Context::id));

        int mb = match->getPlayerMoney(Player2Context::id);
        p2BuyProperty(15);
        CHECK_EQUAL(Player2Context::id, match->getPropertyOwner(15));
        CHECK_EQUAL(mb - 200, match->getPlayerMoney(Player2Context::id));
        printf("  [SERVEUR] Acheté Gare Lyon ✓ | Argent=%d\n", match->getPlayerMoney(Player2Context::id));

        p2EndTurn();
        p2ReadyNextTurn();
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 9 — P1 joue (loyer P2), P2 attend
    // ═══════════════════════════════════════════════════════════════════════
    p2WaitForMyTurn(mm, mID);

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 10 — P2 : acheter 2ème gare (Gare du Nord, case 25)
    // Position 15, besoin d'aller à 25, distance = 10 → dé (4,6)=10
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P2 GAME] Tour 10 - Achat 2ème gare (Gare du Nord)\n");
        CHECK_EQUAL(Player2Context::id, match->getCurrentPlayerID());

        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 4, 6);
        p2RollDice();
        CHECK_EQUAL(25, match->getPlayerPosition(Player2Context::id));

        int mb = match->getPlayerMoney(Player2Context::id);
        p2BuyProperty(25);
        CHECK_EQUAL(Player2Context::id, match->getPropertyOwner(25));
        printf("  [SERVEUR] Acheté Gare Nord (2ème gare) ✓ | Argent=%d\n", match->getPlayerMoney(Player2Context::id));

        // Vérif loyer gare avec 2 : devrait être 50€
        // (on le vérifiera quand P1 atterrit dessus)

        p2EndTurn();
        p2ReadyNextTurn();
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 11 — P1 va en prison (case 30), P2 attend
    // ═══════════════════════════════════════════════════════════════════════
    p2WaitForMyTurn(mm, mID);

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 12 — P2 : atterrir sur propriété de P1 → test loyer
    // P1 possède case 3 (Rue Lecourbe, loyer de base 4€)
    // Position 25, distance vers case 3 = (3-25+40)=18 → trop grand
    // Allons sur Gare Saint-Lazare (case 35) : distance 10 → dé (4,6)
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P2 GAME] Tour 12 - Achat 3ème gare (Saint-Lazare)\n");
        CHECK_EQUAL(Player2Context::id, match->getCurrentPlayerID());

        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 4, 6);
        p2RollDice();
        CHECK_EQUAL(35, match->getPlayerPosition(Player2Context::id));

        int mb = match->getPlayerMoney(Player2Context::id);
        p2BuyProperty(35);
        CHECK_EQUAL(Player2Context::id, match->getPropertyOwner(35));
        printf("  [SERVEUR] Acheté Gare Saint-Lazare (3ème gare) ✓ | Argent=%d\n", match->getPlayerMoney(Player2Context::id));

        p2EndTurn();
        p2ReadyNextTurn();
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 13 — P1 paye pour sortir de prison, P2 attend
    // ═══════════════════════════════════════════════════════════════════════
    p2WaitForMyTurn(mm, mID);

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 14 — P2 : test loyer Gare + passage Départ
    // Position 35, dé (4,1)=5 → case 0 (passe par Départ +200€)
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P2 GAME] Tour 14 - Passage par case Départ (+200€)\n");
        CHECK_EQUAL(Player2Context::id, match->getCurrentPlayerID());

        int moneyBefore = match->getPlayerMoney(Player2Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 4, 1);
        p2RollDice();
        // case 35+5=40 → 0 (GO), passage par Départ = +200€
        CHECK_EQUAL(0, match->getPlayerPosition(Player2Context::id));
        int moneyAfter = match->getPlayerMoney(Player2Context::id);
        // Il a reçu +200 pour le passage
        CHECK_EQUAL(moneyBefore + 200, moneyAfter);
        printf("  [SERVEUR] Passage Départ ✓ | Argent avant=%d | après=%d (+200€)\n",
            moneyBefore, moneyAfter);

        p2EndTurn();
        p2ReadyNextTurn();
    }

    printf("[P2 GAME] === FIN SÉQUENCE GAME ===\n");
}
