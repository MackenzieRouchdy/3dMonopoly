#include "GamePlayer1Test.hpp"
#include "Player1Context.hpp"
#include "Player2Context.hpp"
#include "Player3Context.hpp"
#include "Match.hpp"
#include "GameState.hpp"
#include "IPlayer.hpp"
#include "Code.hpp"
#include "CmdRollDice.hpp"
#include "TestLogger.hpp"
#include <UnitTest++/UnitTest++.h>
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

static void p1RollDice() {
    Player1Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 1}, {"clientID", Player1Context::id}, {"data", json::object()}};
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(20, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 1;
    });
}

static void p1BuyProperty(int propertyID) {
    Player1Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 4}, {"clientID", Player1Context::id}, {"data", {{"propertyID", propertyID}}}};
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 4;
    });
}

static void p1BuyHouse(int propertyID, int totalHouses) {
    Player1Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 5}, {"clientID", Player1Context::id},
                {"data", {{"propertyID", propertyID}, {"totalHouses", totalHouses}}}};
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 5;
    });
}

static void p1EndTurn() {
    Player1Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 6}, {"clientID", Player1Context::id}, {"data", json::object()}};
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 6;
    });
}

static void p1ReadyNextTurn() {
    size_t idxBefore = Player1Context::messages.size();
    json msg = {{"mainID", 3}, {"subID", 7}, {"clientID", Player1Context::id}, {"data", json::object()}};
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p1Poll(120, 50, [&]() {
        auto& msgs = Player1Context::messages;
        for (size_t i = idxBefore; i < msgs.size(); i++) {
            if (msgs[i].contains("mainID") && msgs[i]["mainID"].get<int>() == 4 &&
                msgs[i]["data"].contains("eventType") &&
                msgs[i]["data"]["eventType"].get<int>() == Codes::EventType::TURN_CHANGED)
                return true;
        }
        return false;
    });
}

static void p1WaitForMyTurn(MatchManager* mm, int mID) {
    bool sentReady = false;
    bool myTurn = false;

    p1Poll(600, 50, [&]() {
        Match* m = mm->getMatchByMatchID(mID);
        if (!m) return false;

        if (m->getCurrentPlayerID() == Player1Context::id &&
            (m->getTurnPhase() == GameState::TurnPhase::BEFORE_ROLL ||
             m->getTurnPhase() == GameState::TurnPhase::JAIL_CHOICE)) {
            sentReady = false;
            myTurn = true;
            return true;
        }

        if (m->getCurrentPlayerID() != Player1Context::id &&
            (m->getTurnPhase() == GameState::TurnPhase::WAITING_NEXT_TURN ||
             m->getTurnPhase() == GameState::TurnPhase::WAITING_NEXT_TURN_READY)) {
            if (!sentReady) {
                json msg2 = {
                    {"mainID", 3},
                    {"subID", 7},
                    {"clientID", Player1Context::id},
                    {"data", json::object()}
                };

                Player1Context::c->send(
                    Player1Context::h,
                    msg2.dump(),
                    websocketpp::frame::opcode::text
                );

                sentReady = true;
            }
        } else if (m->getCurrentPlayerID() != Player1Context::id &&
                   m->getTurnPhase() != GameState::TurnPhase::WAITING_NEXT_TURN &&
                   m->getTurnPhase() != GameState::TurnPhase::WAITING_NEXT_TURN_READY) {
            sentReady = false;
        }

        return false;
    });

    CHECK(myTurn);

    Player1Context::lastResponse = json::object();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}
void runPlayer1GameSequence(std::atomic<int>& sharedMatchID, MatchManager* mm) {
    int mID = sharedMatchID.load();
    if (mID == -1) { TLOG("[P1] ERREUR: Pas de matchID!\n"); return; }
    Match* match = mm->getMatchByMatchID(mID);
    if (!match) { TLOG("[P1] ERREUR: Match introuvable!\n"); return; }

    TLOG("\n┌─────────────────────────────────────────────────────┐\n");
    TLOG("│     JOUEUR 1 (ID=%d, GREEDY) - DEBUT DE PARTIE     │\n", Player1Context::id);
    TLOG("│     Argent initial : 1500                           │\n");
    TLOG("└─────────────────────────────────────────────────────┘\n");

    p1Poll(100, 50, [&]() {
        json event = Player1Context::findEvent(Codes::EventType::TURN_CHANGED);
        return !event.empty();
    });

    // ── TOUR 1 : 0→9 (3+6) case9 achat ──────────────────────────────────
    if (match->getCurrentPlayerID() == Player1Context::id) {
        TLOG("\n[P1] ══ TOUR 1 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 3, 6);
        p1RollDice();
        CHECK_EQUAL(9, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(9);
        TLOG("[P1] 3+6 → case 9 (Censier) achat | %d→%d | ✓achat_rue\n",
            av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    // ── TOUR 4 : 9→15(3+3D) GareLyon + 15→27(6+6D) passe + 27→37(4+6) Champs ──
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 4 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 3, 3);
        p1RollDice();
        CHECK_EQUAL(15, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(15);
        TLOG("[P1] 3+3(D) → case 15 (Gare Lyon) P1=1gare | ✓achat_gare\n");

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 6, 6);
        p1RollDice();
        CHECK_EQUAL(27, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 6+6(D) → case 27 (passe sans acheter)\n");

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 6);
        p1RollDice();
        CHECK_EQUAL(37, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(37);
        TLOG("[P1] 4+6 → case 37 (Champs-Elysees) achat | %d→%d | ✓achat_rue\n",
            av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    // ── TOUR 7 : 37→39(1+1D) RuePaix MONOPOLE + 39→2(1+2) Comm→carte200 ──
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 7 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 1);
        p1RollDice();
        CHECK_EQUAL(39, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(39);
        TLOG("[P1] 1+1(D) → case 39 (Rue de la Paix) MONOPOLE DARK_BLUE! | ✓monopole\n");

        Match::setForcedCard(200);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
        p1RollDice();
        CHECK_EQUAL(2, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+2 → case 2 (Comm) carte200+100 GREEDY passe case0+275 | %d→%d | ✓carte200 ✓GREEDY\n",
            av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    // ── TOUR 10 : 2→14(6+6D) + 14→22(4+4D) carte102 + 22→28(3+3D) utility2 → PRISON ──
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 10 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 6, 6);
        p1RollDice();
        CHECK_EQUAL(14, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 6+6(D) → case 14 (loyer=0)\n");

        Match::setForcedCard(102);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 4);
        p1RollDice();
        CHECK_EQUAL(22, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 4+4(D) → case 22 (Chance) carte102 -150 | ✓carte102\n");

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 3, 3);
        p1RollDice();
        CHECK_EQUAL(10, match->getPlayerPosition(Player1Context::id));
        CHECK(match->isPlayerInJail(Player1Context::id));
        TLOG("[P1] 3+3(D) → case 28 (Elec) loyer utility2 → 3 doubles = PRISON | %d→%d | ✓loyer_utility2 ✓3doubles_prison\n",
            av, match->getPlayerMoney(Player1Context::id));
        p1ReadyNextTurn();
    }

    // ── TOUR 13 : sort prison 2+2D → case14 + rejoue 1+4 → case19 ──
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 13 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 2, 2);
        p1RollDice();
        CHECK_EQUAL(14, match->getPlayerPosition(Player1Context::id));
        CHECK(!match->isPlayerInJail(Player1Context::id));
        TLOG("[P1] 2+2(D) → case 14 sort prison | ✓sortie_double\n");

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 4);
        p1RollDice();
        CHECK_EQUAL(19, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+4 → case 19 | %d→%d\n", av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    // ── TOUR 16 : 19→25 (1+5) Gare Nord P1=2gares ──────────────────────
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 16 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 5);
        p1RollDice();
        CHECK_EQUAL(25, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(25);
        TLOG("[P1] 1+5 → case 25 (Gare Nord) P1=2gares | %d→%d | ✓achat_gare\n",
            av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    // ── TOUR 19 : 25→35 (4+6) Gare St-Lazare P1=3gares ─────────────────
    // CRITIQUE: P3 T27 verra P1=3gares → loyer_gare3
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 19 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 6);
        p1RollDice();
        CHECK_EQUAL(35, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(35);
        TLOG("[P1] 4+6 → case 35 (Gare St-Lazare) P1=3gares | %d→%d | ✓achat_gare\n",
            av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    // ── TOUR 22 : 35→0 (1+4) passe case0 GREEDY+275 ─────────────────────
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 22 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 4);
        p1RollDice();
        CHECK_EQUAL(0, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+4 → case 0 GREEDY+275 | %d→%d | ✓GREEDY ✓depart_200\n",
            av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    // ── TOUR 25 : 0→3 (1+2) case3 neutre ────────────────────────────────
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 25 ══════════════════════════════════════════\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
        p1RollDice();
        CHECK_EQUAL(3, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+2 → case 3 neutre\n");
        p1EndTurn(); p1ReadyNextTurn();
    }

    // ── TOUR 28 : 3→5(1+1D) GareMontp P1=4gares + 5→7(1+1D) carte101 + 7→17(4+6) Comm ──
    // CRITIQUE: P3 T30 verra P1=4gares → loyer_gare4
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 28 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 1);
        p1RollDice();
        CHECK_EQUAL(5, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(5);
        TLOG("[P1] 1+1(D) → case 5 (Gare Montparnasse) P1=4gares | ✓achat_gare\n");

        Match::setForcedCard(101);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 1);
        p1RollDice();
        CHECK_EQUAL(7, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+1(D) → case 7 (Chance) carte101 +200 | ✓carte101\n");

        Match::setForcedCard(200);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 6);
        p1RollDice();
        CHECK_EQUAL(17, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 4+6 → case 17 (Comm) carte200 +100 | %d→%d | ✓carte200\n",
            av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    // ── TOUR 31 : 17→27 (4+6) case27 neutre ─────────────────────────────
    // CRITIQUE: P1 DOIT être case27 → P3 T33b THIEF vole P1
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 31 ══════════════════════════════════════════\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 6);
        p1RollDice();
        CHECK_EQUAL(27, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 4+6 → case 27 neutre (P3 T33b THIEF arrive ici)\n");
        p1EndTurn(); p1ReadyNextTurn();
    }

    // ── TOUR 34 : 27→39(6+6D) RuePaix BUILD 3 maisons + 39→2(1+2) Comm ──
        // ── TOUR 34 : 27→39(6+6D) RuePaix BUILD 3 maisons + 39→2(1+2) Comm ──
    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 34 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 6, 6);
        p1RollDice();

        CHECK_EQUAL(39, match->getPlayerPosition(Player1Context::id));
        CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(39));

        p1BuyHouse(39, 1);
        p1BuyHouse(39, 2);
        p1BuyHouse(39, 3);

        CHECK_EQUAL(3, match->getPropertyHouseCount(39));

        TLOG("[P1] 6+6(D) → case 39 BUILD 3 maisons (loyer=1400) | ✓achat_maison\n");

        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
        p1RollDice();

        CHECK_EQUAL(2, match->getPlayerPosition(Player1Context::id));

        TLOG("[P1] 1+2 → case 2 (Comm neutre) | %d→%d\n",
            av, match->getPlayerMoney(Player1Context::id));

        p1EndTurn();
        p1ReadyNextTurn();
    }

    // ── TOURS 37+ : attendre faillites P3 puis P2 ────────────────────────
    for (int tour = 37; tour <= 200; tour += 3) {
        p1WaitForMyTurn(mm, mID);

        bool p2Out = match->getGameState().getPlayer(Player2Context::id).isBankrupt();
        bool p3Out = match->getGameState().getPlayer(Player3Context::id).isBankrupt();

        if (p2Out && p3Out) {
            TLOG("\n[P1] ══ TOUR %d ══ VICTOIRE ! ═════════════════════════\n", tour);
            TLOG("[P1] P2 faillite OUI ✓ | P3 faillite OUI ✓\n");
            TLOG("[P1] Argent final : %d\n", match->getPlayerMoney(Player1Context::id));
            CHECK(match->isGameFinishedCondition());
            TLOG("[P1] ✓ p1_gagne\n");
            break;
        }

        TLOG("\n[P1] ══ TOUR %d ══════════════════════════════════════════\n", tour);
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
        p1RollDice();
        TLOG("[P1] Case %d | %d→%d\n",
            match->getPlayerPosition(Player1Context::id), av,
            match->getPlayerMoney(Player1Context::id));

        if (!match->getGameState().getPlayer(Player1Context::id).isBankrupt()) {
            p1EndTurn(); p1ReadyNextTurn();
        }
    }

    TLOG("\n[P1] FIN | Argent: %d | P2: %s | P3: %s\n",
        match->getPlayerMoney(Player1Context::id),
        match->getGameState().getPlayer(Player2Context::id).isBankrupt() ? "faillite✓" : "vivant",
        match->getGameState().getPlayer(Player3Context::id).isBankrupt() ? "faillite✓" : "vivant");
}
