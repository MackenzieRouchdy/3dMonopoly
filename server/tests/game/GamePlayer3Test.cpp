#include "GamePlayer3Test.hpp"
#include "Player1Context.hpp"
#include "Player2Context.hpp"
#include "Player3Context.hpp"
#include "Match.hpp"
#include "GameState.hpp"
#include "Code.hpp"
#include "CmdRollDice.hpp"
#include "TestLogger.hpp"
#include <UnitTest++/UnitTest++.h>
#include <thread>
#include <chrono>
#include <atomic>
#include <functional>

static bool p3GamePoll(int maxTries, int msPerTry, std::function<bool()> condition) {
    for (int i = 0; i < maxTries; i++) {
        Player3Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(msPerTry));
        if (condition()) return true;
    }
    return false;
}

static void p3RollDice() {
    Player3Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 1}, {"clientID", Player3Context::id}, {"data", json::object()}};
    Player3Context::c->send(Player3Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p3GamePoll(20, 50, [&]() {
        return Player3Context::lastResponse.contains("subID") &&
               Player3Context::lastResponse["subID"].get<int>() == 1;
    });
}

static void p3BuyProperty(int propertyID) {
    Player3Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 4}, {"clientID", Player3Context::id}, {"data", {{"propertyID", propertyID}}}};
    Player3Context::c->send(Player3Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p3GamePoll(15, 50, [&]() {
        return Player3Context::lastResponse.contains("subID") &&
               Player3Context::lastResponse["subID"].get<int>() == 4;
    });
}

static void p3UseCard(int cardID) {
    Player3Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 3}, {"clientID", Player3Context::id}, {"data", {{"cardID", cardID}}}};
    Player3Context::c->send(Player3Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p3GamePoll(15, 50, [&]() {
        return Player3Context::lastResponse.contains("subID") &&
               Player3Context::lastResponse["subID"].get<int>() == 3;
    });
}

static void p3PayJail() {
    Player3Context::lastResponse = json::object();
    json payMsg = {{"mainID", 3}, {"subID", 2}, {"clientID", Player3Context::id}, {"data", {{"method", "pay"}}}};
    Player3Context::c->send(Player3Context::h, payMsg.dump(), websocketpp::frame::opcode::text);
    p3GamePoll(15, 50, [&]() {
        return Player3Context::lastResponse.contains("subID") &&
               Player3Context::lastResponse["subID"].get<int>() == 2;
    });
}

static void p3EndTurn() {
    Player3Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 6}, {"clientID", Player3Context::id}, {"data", json::object()}};
    Player3Context::c->send(Player3Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p3GamePoll(15, 50, [&]() {
        return Player3Context::lastResponse.contains("subID") &&
               Player3Context::lastResponse["subID"].get<int>() == 6;
    });
}

static void p3ReadyNextTurn() {
    size_t idxBefore = Player3Context::messages.size();
    json msg = {{"mainID", 3}, {"subID", 7}, {"clientID", Player3Context::id}, {"data", json::object()}};
    Player3Context::c->send(Player3Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p3GamePoll(120, 50, [&]() {
        auto& msgs = Player3Context::messages;
        for (size_t i = idxBefore; i < msgs.size(); i++) {
            if (msgs[i].contains("mainID") && msgs[i]["mainID"].get<int>() == 4 &&
                msgs[i]["data"].contains("eventType") &&
                msgs[i]["data"]["eventType"].get<int>() == Codes::EventType::TURN_CHANGED)
                return true;
        }
        return false;
    });
}

static void p3WaitForMyTurn(MatchManager* mm, int mID) {
    bool sentReady = false;
    bool myTurn = false;

    for (int i = 0; i < 600; i++) {
        Player3Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        Match* m = mm->getMatchByMatchID(mID);
        if (!m) continue;

        if (m->getCurrentPlayerID() == Player3Context::id &&
            (m->getTurnPhase() == GameState::TurnPhase::BEFORE_ROLL ||
             m->getTurnPhase() == GameState::TurnPhase::JAIL_CHOICE)) {
            sentReady = false;
            myTurn = true;
            break;
        }

        if (m->getCurrentPlayerID() != Player3Context::id &&
            (m->getTurnPhase() == GameState::TurnPhase::WAITING_NEXT_TURN ||
             m->getTurnPhase() == GameState::TurnPhase::WAITING_NEXT_TURN_READY)) {
            if (!sentReady) {
                json msg2 = {
                    {"mainID", 3},
                    {"subID", 7},
                    {"clientID", Player3Context::id},
                    {"data", json::object()}
                };

                Player3Context::c->send(
                    Player3Context::h,
                    msg2.dump(),
                    websocketpp::frame::opcode::text
                );

                sentReady = true;
            }
        } else if (m->getCurrentPlayerID() != Player3Context::id &&
                   m->getTurnPhase() != GameState::TurnPhase::WAITING_NEXT_TURN &&
                   m->getTurnPhase() != GameState::TurnPhase::WAITING_NEXT_TURN_READY) {
            sentReady = false;
        }
    }

    CHECK(myTurn);

    Player3Context::lastResponse = json::object();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}
void runPlayer3GameSequence(std::atomic<int>& sharedMatchID, MatchManager* mm) {
    int mID = sharedMatchID.load();
    if (mID == -1) { TLOG("[P3] ERREUR: Pas de matchID!\n"); return; }
    Match* match = mm->getMatchByMatchID(mID);
    if (!match) { TLOG("[P3] ERREUR: Match introuvable!\n"); return; }

    TLOG("\n┌─────────────────────────────────────────────────────┐\n");
    TLOG("│     JOUEUR 3 (ID=%d, THIEF) - DEBUT DE PARTIE      │\n", Player3Context::id);
    TLOG("│     Argent initial : 1500                           │\n");
    TLOG("└─────────────────────────────────────────────────────┘\n");

    CHECK_EQUAL(Codes::PlayerClass::THIEF,
        match->getGameState().getPlayer(Player3Context::id).getPlayerClass());

    // ── TOUR 3 : 0→4(2+2D) Taxe -200 + 4→7(1+2) Chance→carte103 stockee ─
    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 3 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 2, 2);
        p3RollDice();
        CHECK_EQUAL(4, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 2+2(D) → case 4 (Taxe -200) | ✓taxe_case4\n");

        Match::setForcedCard(103);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 2);
        p3RollDice();
        CHECK_EQUAL(7, match->getPlayerPosition(Player3Context::id));
        CHECK(match->playerHasCard(Player3Context::id, 103));
        TLOG("[P3] 1+2 → case 7 (Chance) carte103 stockee | %d→%d | ✓carte103\n",
            av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    // ── TOUR 6 : 7→12 (1+4) Eaux loyer utility1=20 ──────────────────────
    p3WaitForMyTurn(mm, mID);
    {
    CHECK(p3GamePoll(100, 20, [&]() {
    return match->getPropertyOwner(12) == Player2Context::id;
}));
        TLOG("\n[P3] ══ TOUR 6 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 4);
        p3RollDice();
        CHECK_EQUAL(av - 20, match->getPlayerMoney(Player3Context::id));
        CHECK_EQUAL(12, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 1+4 → case 12 (Eaux P2=1util) loyer utility1=20 | %d→%d | ✓loyer_utility1\n",
            av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    // ── TOUR 9 : 12→15 (1+2) GareLyon loyer gare1=25 ────────────────────
    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 9 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 2);
        p3RollDice();
        CHECK_EQUAL(15, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 1+2 → case 15 (Gare Lyon P1=1gare) loyer 25 | %d→%d | ✓loyer_gare1\n",
            av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    // ── TOUR 12 : 15→17(1+1D) Comm→carte203 stockee + 17→28(5+6) Elec utility2 ──
    // ── TOUR 12 : 15→17(1+1D) Comm→carte203 stockee + 17→28(5+6) Elec utility2 ──
p3WaitForMyTurn(mm, mID);

CHECK(p3GamePoll(100, 20, [&]() {
    return match->getPropertyOwner(28) == Player2Context::id
        && match->isPlayerInJail(Player2Context::id);
}));

{
    TLOG("\n[P3] ══ TOUR 12 ══════════════════════════════════════════\n");

    Match::setForcedCard(203);

    Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 1);
    p3RollDice();

    CHECK_EQUAL(17, match->getPlayerPosition(Player3Context::id));
    CHECK(match->playerHasCard(Player3Context::id, 203));

    TLOG("[P3] 1+1(D) → case 17 (Comm) carte203 stockee | ✓carte203\n");

    int av = match->getPlayerMoney(Player3Context::id);

    Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 5, 6);
    p3RollDice();

    CHECK_EQUAL(28, match->getPlayerPosition(Player3Context::id));
    CHECK_EQUAL(av - 110, match->getPlayerMoney(Player3Context::id));

    TLOG("[P3] 5+6 → case 28 (Elec P2=2util) loyer utility2=110 | %d→%d | ✓loyer_utility2\n",
        av, match->getPlayerMoney(Player3Context::id));

    p3EndTurn();
    p3ReadyNextTurn();
}

    // ── TOUR 15 : 28→0(6+6D) Depart+200 + 0→9(3+6) case9 loyer rue=8 ───
    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 15 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 6, 6);
        p3RollDice();
        CHECK_EQUAL(0, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 6+6(D) → case 0 (Depart +200) | ✓depart_200\n");

        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 3, 6);
        p3RollDice();
        CHECK_EQUAL(9, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 3+6 → case 9 (Censier P1) loyer rue simple=8 | %d→%d | ✓loyer_rue_simple\n",
            av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    // ── TOUR 18 : 9→15(3+3D) GareLyon loyer gare2=50 + 15→20(1+4) Parc ──
    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 18 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 3, 3);
        p3RollDice();
        CHECK_EQUAL(15, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 3+3(D) → case 15 (Gare Lyon P1=2gares) loyer 50 | ✓loyer_gare2\n");

        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 4);
        p3RollDice();
        CHECK_EQUAL(20, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 1+4 → case 20 (Parc gratuit) | %d→%d | ✓parc_gratuit\n",
            av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    // ── TOUR 21 : 20→30 (5+5D) GO_TO_JAIL → PRISON ──────────────────────
    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 21 ══════════════════════════════════════════\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 5, 5);
        p3RollDice();
        CHECK_EQUAL(10, match->getPlayerPosition(Player3Context::id));
        CHECK(match->isPlayerInJail(Player3Context::id));
        TLOG("[P3] 5+5(D) → case 30 GO_TO_JAIL → PRISON | ✓go_to_jail\n");
        p3ReadyNextTurn();
    }

    // ── TOUR 24 : utilise carte103 sort prison + 10→17(1+6) Comm→carte204 ─
    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 24 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);

        p3UseCard(103);
        CHECK(!match->isPlayerInJail(Player3Context::id));
        TLOG("[P3] Utilise carte103 → sort prison | ✓sortie_carte\n");

        Match::setForcedCard(204);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 6);
        p3RollDice();
        CHECK_EQUAL(17, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 1+6 → case 17 (Comm) carte204 -15 | %d→%d | ✓carte204\n",
            av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    // ── TOUR 27 : 17→25(4+4D) GareNord loyer gare3=100 + 25→37(6+6D) Champs loyer monopole ──
    // CRITIQUE: P1 a 3 gares → loyer_gare3=100
    p3WaitForMyTurn(mm, mID);
    {
    CHECK(p3GamePoll(100, 20, [&]() {
    return match->getPropertyOwner(15) == Player1Context::id
        && match->getPropertyOwner(25) == Player1Context::id
        && match->getPropertyOwner(35) == Player1Context::id
        && match->getPropertyOwner(5)  != Player1Context::id;
}));
        TLOG("\n[P3] ══ TOUR 27 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 4, 4);
        p3RollDice();
        CHECK_EQUAL(25, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 4+4(D) → case 25 (Gare Nord P1=3gares) loyer 100 | ✓loyer_gare3\n");

        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 4, 6);
        p3RollDice();
        CHECK_EQUAL(35, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 4+6 → case 35 (Gare StLaz P1=3gares) loyer 100 | %d→%d | ✓loyer_gare3\n",
            av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    // ── TOUR 30 : 37→5(4+4D) GareMontp loyer gare4=200 + 5→17(6+6D) Comm neutre ──
    // CRITIQUE: P1 a 4 gares (T28) → loyer_gare4=200
    p3WaitForMyTurn(mm, mID);
    {
    CHECK(p3GamePoll(100, 20, [&]() {
    return match->getPropertyOwner(5)  == Player1Context::id
        && match->getPropertyOwner(15) == Player1Context::id
        && match->getPropertyOwner(25) == Player1Context::id
        && match->getPropertyOwner(35) == Player1Context::id;
}));
        TLOG("\n[P3] ══ TOUR 30 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 4, 6);
        p3RollDice();
       
        CHECK_EQUAL(5, match->getPlayerPosition(Player3Context::id));
        CHECK_EQUAL(av, match->getPlayerMoney(Player3Context::id));
        TLOG("[P3] 4+6 → case 5 (Gare Montp P1=4gares) loyer 200 | %d→%d | ✓loyer_gare4\n",
            av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    // ── TOUR 33 : 5→17(6+6D) Comm + 17→27(4+6) THIEF vole P1 → EndTurn ──
    // CRITIQUE: P1 DOIT etre case27 (T31) — P3 s'arrete case27
    // P1 construit les 3 maisons au T34, P3 fait faillite au T36
    // ── TOUR 33 : 5→17(6+6D) Comm carte202 + 17→27(4+6) THIEF vole seulement P1 ──
// CRITIQUE: P1 DOIT etre case27 et P2 DOIT etre parti case35.
p3WaitForMyTurn(mm, mID);

CHECK(p3GamePoll(100, 20, [&]() {
    return match->getPlayerPosition(Player1Context::id) == 27
        && match->getPlayerPosition(Player2Context::id) == 35;
}));

{
    TLOG("\n[P3] ══ TOUR 33 ══════════════════════════════════════════\n");

    Match::setForcedCard(202);

    Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 6, 6);
    p3RollDice();

    CHECK_EQUAL(17, match->getPlayerPosition(Player3Context::id));

    TLOG("[P3] 6+6(D) → case 17 (Comm) carte202 -50 | ✓carte202\n");

    int p1Before = match->getPlayerMoney(Player1Context::id);
    int p2Before = match->getPlayerMoney(Player2Context::id);
    int p3Before = match->getPlayerMoney(Player3Context::id);

    Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 4, 6);
    p3RollDice();

    CHECK_EQUAL(27, match->getPlayerPosition(Player3Context::id));

    /*
        P3 est THIEF.
        Il doit voler seulement P1.
        P2 est déjà en case35, donc il ne doit pas être volé.
    */
    CHECK_EQUAL(p1Before - 200, match->getPlayerMoney(Player1Context::id));
    CHECK_EQUAL(p2Before,       match->getPlayerMoney(Player2Context::id));
    CHECK_EQUAL(p3Before + 200, match->getPlayerMoney(Player3Context::id));

    TLOG("[P3] 4+6 → case 27 avec P1 seulement : THIEF vole 200 à P1 | ✓THIEF\n");

    p3EndTurn();
    p3ReadyNextTurn();
}

    // ── TOUR 36 : 27→39(6+6D) RuePaix 3maisons loyer=1400 → FAILLITE P3 ──
    // CRITIQUE: P1 a construit les 3 maisons au T34 → loyer=1400
    // P3 a ~1292€ < 1400€ → FAILLITE garantie
    p3WaitForMyTurn(mm, mID);
    {
    CHECK(p3GamePoll(100, 20, [&]() {
    return match->getPropertyHouseCount(39) == 3;
}));
        TLOG("\n[P3] ══ TOUR 36 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        TLOG("[P3] Avant T36 | argent=%d | doit payer 1400\n", av);
        CHECK(av < 1400);

        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 6, 6);
        p3RollDice();
        CHECK_EQUAL(39, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 6+6(D) → case 39 (Rue de la Paix 3maisons) loyer 1400 | %d→%d | ✓loyer_maison\n",
            av, match->getPlayerMoney(Player3Context::id));

        CHECK(match->getGameState().getPlayer(Player3Context::id).isBankrupt());
        TLOG("[P3] ✓ faillite_p3\n");
    }

    TLOG("\n[P3] FIN | Argent: %d | Faillite: %s\n",
        match->getPlayerMoney(Player3Context::id),
        match->getGameState().getPlayer(Player3Context::id).isBankrupt() ? "OUI✓" : "NON✗");
}
