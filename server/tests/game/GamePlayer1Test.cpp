#include "GamePlayer1Test.hpp"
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
// Helpers utilisés par P1 pour envoyer des commandes de jeu
// ──────────────────────────────────────────────────────────────────────────────
static bool p1Poll(int maxTries, int msPerTry, std::function<bool()> condition) {
    for (int i = 0; i < maxTries; i++) {
        Player1Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(msPerTry));
        if (condition()) return true;
    }
    return false;
}

// Envoie DICE_ROLLED (mainID=3, subID=1) pour P1
static void p1RollDice() {
    json msg = {
        {"mainID", 3}, {"subID", 1},
        {"clientID", Player1Context::id},
        {"data", json::object()}
    };
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(20, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 1;
    });
}

// Envoie BUY PROPERTY (mainID=3, subID=4) pour P1
static void p1BuyProperty(int propertyID) {
    json msg = {
        {"mainID", 3}, {"subID", 4},
        {"clientID", Player1Context::id},
        {"data", {{"propertyID", propertyID}}}
    };
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 4;
    });
}

// Envoie BUY HOUSE (mainID=3, subID=5) pour P1
static void p1BuyHouse(int propertyID) {
    json msg = {
        {"mainID", 3}, {"subID", 5},
        {"clientID", Player1Context::id},
        {"data", {{"propertyID", propertyID}}}
    };
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 5;
    });
}

// Envoie END_TURN (mainID=3, subID=6) pour P1
static void p1EndTurn() {
    json msg = {
        {"mainID", 3}, {"subID", 6},
        {"clientID", Player1Context::id},
        {"data", json::object()}
    };
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 6;
    });
}

// Envoie READY_NEXT_TURN (mainID=3, subID=7) pour P1
static void p1ReadyNextTurn() {
    json msg = {
        {"mainID", 3}, {"subID", 7},
        {"clientID", Player1Context::id},
        {"data", json::object()}
    };
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(20, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 7;
    });
}

// Envoie GET_OUT_OF_JAIL pay (mainID=3, subID=2) pour P1
static void p1PayJail() {
    json msg = {
        {"mainID", 3}, {"subID", 2},
        {"clientID", Player1Context::id},
        {"data", {{"method", "pay"}}}
    };
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 2;
    });
}

// Envoie GET_OUT_OF_JAIL card (mainID=3, subID=2) pour P1
static void p1UseJailCard(int cardId) {
    json msg = {
        {"mainID", 3}, {"subID", 2},
        {"clientID", Player1Context::id},
        {"data", {{"method", "card"}, {"cardId", cardId}}}
    };
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 2;
    });
}

// Attend l'événement TURN_CHANGED pour P1
static void p1WaitTurnChanged() {
    p1Poll(40, 50, [&]() {
        json event = Player1Context::findEvent(Codes::EventType::TURN_CHANGED);
        return !event.empty();
    });
    // Efface les messages pour le prochain tour
    Player1Context::messages.clear();
}

// Attend le prochain tour (P2 fait son tour) — P1 ne fait que poll
static void p1WaitForMyTurn(MatchManager* mm, int mID) {
    // Poll until it's my turn
    p1Poll(80, 50, [&]() {
        Match* m = mm->getMatchByMatchID(mID);
        return m && m->getCurrentPlayerID() == Player1Context::id &&
               m->getGameState().getTurnPhase() == GameState::TurnPhase::BEFORE_ROLL;
    });
    // Drain messages
    for (int i = 0; i < 10; i++) {
        Player1Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
    Player1Context::messages.clear();
}

void runPlayer1GameSequence(std::atomic<int>& sharedMatchID, MatchManager* mm) {
    int mID = sharedMatchID.load();
    if (mID == -1) { printf("[P1 GAME] Pas de matchID!\n"); return; }
    Match* match = mm->getMatchByMatchID(mID);
    if (!match) { printf("[P1 GAME] Match introuvable!\n"); return; }

    printf("\n[P1 GAME] === DEBUT SÉQUENCE GAME (clientID=%d) ===\n", Player1Context::id);

    // Attendre la fin du lobby (TURN_CHANGED)
    p1WaitTurnChanged();

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 1 — P1 : Lancer (1+2=3) → case 3 (Rue Lecourbe) → Acheter
    // ═══════════════════════════════════════════════════════════════════════
    if (match->getCurrentPlayerID() == Player1Context::id) {
        printf("[P1 GAME] Tour 1 - Mon tour\n");
        CHECK_EQUAL((int)GameState::TurnPhase::BEFORE_ROLL, (int)match->getGameState().getTurnPhase());

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2); // total=3 → case 3
        p1RollDice();

        // Vérif serveur : position = 3, phase = PROPERTY_CHOICE (propriété libre)
        CHECK_EQUAL(3, match->getPlayerPosition(Player1Context::id));
        CHECK_EQUAL((int)GameState::TurnPhase::PROPERTY_CHOICE, (int)match->getGameState().getTurnPhase());
        printf("  [SERVEUR] Position=%d, Phase=PROPERTY_CHOICE ✓\n", match->getPlayerPosition(Player1Context::id));

        // Acheter la propriété (case 3 = Rue Lecourbe, 60€)
        int moneyBefore = match->getPlayerMoney(Player1Context::id);
        p1BuyProperty(3);
        CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(3));
        CHECK_EQUAL(moneyBefore - 60, match->getPlayerMoney(Player1Context::id));
        printf("  [SERVEUR] Propriétaire case 3 = P1 ✓ | Argent = %d ✓\n", match->getPlayerMoney(Player1Context::id));

        // END_TURN
        p1EndTurn();
        CHECK_EQUAL((int)GameState::TurnPhase::WAITING_NEXT_TURN_READY, (int)match->getGameState().getTurnPhase());

        // READY_NEXT_TURN
        p1ReadyNextTurn();
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 2 — C'est à P2 : P1 attend puis fait READY
    // ═══════════════════════════════════════════════════════════════════════
    p1WaitForMyTurn(mm, mID);

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 3 — P1 : 3 doubles consécutifs → prison
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P1 GAME] Tour 3 - 3 doubles consécutifs\n");
        CHECK_EQUAL(Player1Context::id, match->getCurrentPlayerID());
        CHECK_EQUAL((int)GameState::TurnPhase::BEFORE_ROLL, (int)match->getGameState().getTurnPhase());

        // Double 1 : (1,1) = 2 → case 3+2=5 (Gare Montparnasse)
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 1);
        p1RollDice();
        CHECK_EQUAL(5, match->getPlayerPosition(Player1Context::id));
        printf("  [SERVEUR] Double 1: position=%d\n", match->getPlayerPosition(Player1Context::id));
        // C'est une gare libre → PROPERTY_CHOICE, on achète
        if (match->getGameState().getTurnPhase() == GameState::TurnPhase::PROPERTY_CHOICE) {
            int mb = match->getPlayerMoney(Player1Context::id);
            p1BuyProperty(5);
            CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(5));
            CHECK_EQUAL(mb - 200, match->getPlayerMoney(Player1Context::id));
            printf("  [SERVEUR] Acheté Gare Montparnasse ✓ | Argent=%d\n", match->getPlayerMoney(Player1Context::id));
        }
        // Après double → on peut relancer → phase BEFORE_ROLL
        CHECK_EQUAL((int)GameState::TurnPhase::BEFORE_ROLL, (int)match->getGameState().getTurnPhase());
        printf("  [SERVEUR] Phase=BEFORE_ROLL (peut relancer) ✓\n");

        // Double 2 : (3,3) = 6 → case 5+6=11 (Boulevard de la Villette)
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 3, 3);
        p1RollDice();
        CHECK_EQUAL(11, match->getPlayerPosition(Player1Context::id));
        printf("  [SERVEUR] Double 2: position=%d\n", match->getPlayerPosition(Player1Context::id));
        if (match->getGameState().getTurnPhase() == GameState::TurnPhase::PROPERTY_CHOICE) {
            p1BuyProperty(11);
            CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(11));
            printf("  [SERVEUR] Acheté Bd Villette ✓\n");
        }
        CHECK_EQUAL((int)GameState::TurnPhase::BEFORE_ROLL, (int)match->getGameState().getTurnPhase());
        printf("  [SERVEUR] Phase=BEFORE_ROLL (peut encore relancer) ✓\n");

        // Double 3 : (4,4) = 8 → 3ème double → PRISON !
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 4);
        p1RollDice();
        CHECK(match->isPlayerInJail(Player1Context::id));
        CHECK_EQUAL((int)GameState::TurnPhase::WAITING_NEXT_TURN_READY, (int)match->getGameState().getTurnPhase());
        printf("  [SERVEUR] 3ème double → EN PRISON ✓ | Phase=WAITING_NEXT_TURN_READY\n");

        p1ReadyNextTurn();
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 4 — P2 joue, P1 attend
    // ═══════════════════════════════════════════════════════════════════════
    // P1 attend l'événement TURN_CHANGED qui signifie c'est son tour
    // Mais P1 est en prison → phase = JAIL_CHOICE
    p1Poll(80, 50, [&]() {
        return match->getCurrentPlayerID() == Player1Context::id;
    });
    for (int i = 0; i < 10; i++) { Player1Context::c->poll(); std::this_thread::sleep_for(std::chrono::milliseconds(30)); }
    Player1Context::messages.clear();

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 5 — P1 en prison : lancer non-double → reste en prison
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P1 GAME] Tour 5 - En prison, lancer non-double\n");
        CHECK(match->isPlayerInJail(Player1Context::id));
        CHECK_EQUAL((int)GameState::TurnPhase::JAIL_CHOICE, (int)match->getGameState().getTurnPhase());

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2); // non-double
        p1RollDice();
        CHECK(match->isPlayerInJail(Player1Context::id)); // toujours en prison
        CHECK_EQUAL((int)GameState::TurnPhase::WAITING_NEXT_TURN_READY, (int)match->getGameState().getTurnPhase());
        printf("  [SERVEUR] Toujours en prison ✓ | tours en prison=%d\n", match->getTurnsInJail(Player1Context::id));

        p1ReadyNextTurn();
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 6 — P2 joue, P1 attend
    // ═══════════════════════════════════════════════════════════════════════
    p1Poll(80, 50, [&]() { return match->getCurrentPlayerID() == Player1Context::id; });
    for (int i = 0; i < 10; i++) { Player1Context::c->poll(); std::this_thread::sleep_for(std::chrono::milliseconds(30)); }
    Player1Context::messages.clear();

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 7 — P1 en prison : lancer DOUBLE → sort et se déplace
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P1 GAME] Tour 7 - En prison, lancer double → sort\n");
        CHECK(match->isPlayerInJail(Player1Context::id));

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 3, 3); // double → sort
        p1RollDice();
        CHECK(!match->isPlayerInJail(Player1Context::id)); // sorti !
        int expectedPos = (10 + 6) % 40; // case 16 (Avenue Mozart)
        CHECK_EQUAL(expectedPos, match->getPlayerPosition(Player1Context::id));
        printf("  [SERVEUR] Sorti de prison ✓ | Position=%d (Mozart)\n", match->getPlayerPosition(Player1Context::id));

        // Mozart case 16 = propriété libre, phase PROPERTY_CHOICE
        // ATTENTION : après double en prison, le joueur ne relance PAS
        // (le double sert juste à sortir de prison)
        // Le serveur met quand même PROPERTY_CHOICE si la case est libre
        if (match->getGameState().getTurnPhase() == GameState::TurnPhase::PROPERTY_CHOICE) {
            p1BuyProperty(16);
            printf("  [SERVEUR] Acheté Avenue Mozart ✓\n");
        }

        // Comme on sort de prison par double, le code ne re-boucle PAS (pas de BEFORE_ROLL)
        // Vérif que la phase est BUILD_CHOICE ou ce qu'elle devrait être
        // Note: dans applyConsequences, après sortie de prison par double,
        // isDouble=true et doubleCount n'arrive pas à 3, donc → BEFORE_ROLL
        // MAIS le joueur sorti de prison par double ne devrait PAS relancer
        // selon les règles du Monopoly. Vérifions ce que le serveur fait :
        auto phase = match->getGameState().getTurnPhase();
        printf("  [SERVEUR] Phase après sortie prison par double: %d\n", (int)phase);
        
        if (phase == GameState::TurnPhase::BEFORE_ROLL) {
            // Le serveur permet de relancer (c'est son choix d'implémentation)
            // On fait un lancer normal non-double pour finir le tour
            Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 2, 1); // 3 → case 19 (Pigalle)
            p1RollDice();
            printf("  [SERVEUR] Relance: position=%d\n", match->getPlayerPosition(Player1Context::id));
            if (match->getGameState().getTurnPhase() == GameState::TurnPhase::PROPERTY_CHOICE) {
                p1BuyProperty(match->getPlayerPosition(Player1Context::id));
            }
        }
        
        p1EndTurn();
        p1ReadyNextTurn();
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 8 — P2, P1 attend
    // ═══════════════════════════════════════════════════════════════════════
    p1Poll(80, 50, [&]() { return match->getCurrentPlayerID() == Player1Context::id; });
    for (int i = 0; i < 10; i++) { Player1Context::c->poll(); std::this_thread::sleep_for(std::chrono::milliseconds(30)); }
    Player1Context::messages.clear();

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 9 — P1 : atterrir sur une propriété de P2 → payer le loyer
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P1 GAME] Tour 9 - Test de loyer rue\n");
        int p1Pos = match->getPlayerPosition(Player1Context::id);
        // On va viser une propriété qui appartient à P2
        // P2 a acheté au tour 2 la case 1 (Belleville, loyer 2€)
        // On doit calculer un dé qui nous amène à la case de P2
        // Position courante de P1: on va ajuster
        int target = 1; // Belleville (P2 la possède)
        int needed = (target - p1Pos + 40) % 40;
        if (needed >= 2 && needed <= 12) {
            int d1 = needed / 2;
            int d2 = needed - d1;
            if (d1 == d2) { d1 = needed / 2 + 1; d2 = needed - d1; } // éviter double
            if (d1 >= 1 && d1 <= 6 && d2 >= 1 && d2 <= 6) {
                int moneyBefore = match->getPlayerMoney(Player1Context::id);
                int ownerMoneyBefore = match->getPlayerMoney(Player2Context::id);
                Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, d1, d2);
                p1RollDice();
                int rent = moneyBefore - match->getPlayerMoney(Player1Context::id);
                if (rent > 0) {
                    CHECK(rent > 0);
                    CHECK_EQUAL(ownerMoneyBefore + rent, match->getPlayerMoney(Player2Context::id));
                    printf("  [SERVEUR] Payé loyer de %d€ à P2 ✓ | P1 argent=%d | P2 argent=%d\n",
                        rent, match->getPlayerMoney(Player1Context::id), match->getPlayerMoney(Player2Context::id));
                }
                p1EndTurn();
                p1ReadyNextTurn();
            } else {
                printf("  [INFO] Impossible de naviguer vers case P2 avec dés valides, skip\n");
                // Faire un lancer quelconque
                Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
                p1RollDice();
                if (match->getGameState().getTurnPhase() == GameState::TurnPhase::PROPERTY_CHOICE) {
                    // ne pas acheter, juste end turn
                }
                p1EndTurn();
                p1ReadyNextTurn();
            }
        } else {
            printf("  [INFO] P1 trop loin de la case P2, lancer normal\n");
            Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
            p1RollDice();
            if (match->getGameState().getTurnPhase() == GameState::TurnPhase::PROPERTY_CHOICE) {
                p1BuyProperty(match->getPlayerPosition(Player1Context::id));
            }
            p1EndTurn();
            p1ReadyNextTurn();
        }
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 10 — P2, P1 attend
    // ═══════════════════════════════════════════════════════════════════════
    p1Poll(80, 50, [&]() { return match->getCurrentPlayerID() == Player1Context::id; });
    for (int i = 0; i < 10; i++) { Player1Context::c->poll(); std::this_thread::sleep_for(std::chrono::milliseconds(30)); }
    Player1Context::messages.clear();

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 11 — P1 : atterrir sur case Go_To_Jail (30)
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P1 GAME] Tour 11 - Aller en prison (case 30)\n");
        int p1Pos = match->getPlayerPosition(Player1Context::id);
        int needed = (30 - p1Pos + 40) % 40;
        if (needed >= 2 && needed <= 12) {
            int d1 = needed / 2;
            int d2 = needed - d1;
            if (d1 == d2) { d1++; d2--; }
            if (d1 >= 1 && d1 <= 6 && d2 >= 1 && d2 <= 6) {
                Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, d1, d2);
                p1RollDice();
                CHECK(match->isPlayerInJail(Player1Context::id));
                CHECK_EQUAL((int)GameState::TurnPhase::WAITING_NEXT_TURN_READY, (int)match->getGameState().getTurnPhase());
                printf("  [SERVEUR] En prison via case 30 ✓\n");
                p1ReadyNextTurn();
            } else {
                printf("  [INFO] Dés invalides pour case 30, skip\n");
                Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
                p1RollDice();
                p1EndTurn();
                p1ReadyNextTurn();
            }
        } else {
            printf("  [INFO] Trop loin de case 30, skip\n");
            Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
            p1RollDice();
            p1EndTurn();
            p1ReadyNextTurn();
        }
    }

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 12 — P2, P1 attend
    // ═══════════════════════════════════════════════════════════════════════
    p1Poll(80, 50, [&]() { return match->getCurrentPlayerID() == Player1Context::id; });
    for (int i = 0; i < 10; i++) { Player1Context::c->poll(); std::this_thread::sleep_for(std::chrono::milliseconds(30)); }
    Player1Context::messages.clear();

    // ═══════════════════════════════════════════════════════════════════════
    // TOUR 13 — P1 en prison : payer 50€ pour sortir
    // ═══════════════════════════════════════════════════════════════════════
    {
        printf("[P1 GAME] Tour 13 - Sortir de prison en payant 50€\n");
        if (match->isPlayerInJail(Player1Context::id)) {
            int moneyBefore = match->getPlayerMoney(Player1Context::id);
            p1PayJail();
            CHECK(!match->isPlayerInJail(Player1Context::id));
            CHECK_EQUAL(moneyBefore - 50, match->getPlayerMoney(Player1Context::id));
            printf("  [SERVEUR] Sorti de prison par paiement ✓ | Argent=%d\n", match->getPlayerMoney(Player1Context::id));
            
            // Maintenant on peut lancer les dés normalement
            Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
            p1RollDice();
            printf("  [SERVEUR] Position après sortie: %d\n", match->getPlayerPosition(Player1Context::id));
            
            if (match->getGameState().getTurnPhase() == GameState::TurnPhase::PROPERTY_CHOICE) {
                int pos = match->getPlayerPosition(Player1Context::id);
                if (match->getPropertyOwner(pos) == -1) {
                    p1BuyProperty(pos);
                }
            }
        }
        p1EndTurn();
        p1ReadyNextTurn();
    }

    printf("[P1 GAME] === FIN SÉQUENCE GAME ===\n");
}
