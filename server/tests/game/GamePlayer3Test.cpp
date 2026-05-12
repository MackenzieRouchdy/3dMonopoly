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
    CHECK(p3GamePoll(20, 50, [&]() {
        return Player3Context::lastResponse.contains("subID") &&
               Player3Context::lastResponse["subID"].get<int>() == 1;
    }));
}

static void p3UseCard(int cardID) {
    Player3Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 3}, {"clientID", Player3Context::id}, {"data", {{"cardID", cardID}}}};
    Player3Context::c->send(Player3Context::h, msg.dump(), websocketpp::frame::opcode::text);
    CHECK(p3GamePoll(15, 50, [&]() {
        return Player3Context::lastResponse.contains("subID") &&
               Player3Context::lastResponse["subID"].get<int>() == 3;
    }));
}

static void p3EndTurn() {
    Player3Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 6}, {"clientID", Player3Context::id}, {"data", json::object()}};
    Player3Context::c->send(Player3Context::h, msg.dump(), websocketpp::frame::opcode::text);
    CHECK(p3GamePoll(15, 50, [&]() {
        return Player3Context::lastResponse.contains("subID") &&
               Player3Context::lastResponse["subID"].get<int>() == 6;
    }));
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
                json msg2 = {{"mainID", 3}, {"subID", 7}, {"clientID", Player3Context::id}, {"data", json::object()}};
                Player3Context::c->send(Player3Context::h, msg2.dump(), websocketpp::frame::opcode::text);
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

    CHECK_EQUAL(Codes::PlayerClass::THIEF, match->getGameState().getPlayer(Player3Context::id).getPlayerClass());

    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 3 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 2, 2);
        p3RollDice(); CHECK_EQUAL(4, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 2+2(D) → case 4 Taxe -200 | ✓taxe_case4\n");
        Match::setForcedCard(103);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 2);
        p3RollDice(); CHECK_EQUAL(7, match->getPlayerPosition(Player3Context::id)); CHECK(match->playerHasCard(Player3Context::id, 103));
        TLOG("[P3] 1+2 → case 7 carte103 stockee | %d→%d | ✓carte103\n", av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    p3WaitForMyTurn(mm, mID);
    CHECK(p3GamePoll(100, 20, [&]() { return match->getPropertyOwner(12) == Player2Context::id && match->getPlayerPosition(Player2Context::id) == 17; }));
    {
        TLOG("\n[P3] ══ TOUR 6 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 4);
        p3RollDice(); CHECK_EQUAL(12, match->getPlayerPosition(Player3Context::id)); CHECK_EQUAL(av - 20, match->getPlayerMoney(Player3Context::id));
        TLOG("[P3] 1+4 → case 12 loyer utility1=20 | %d→%d | ✓loyer_utility1\n", av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 9 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 2);
        p3RollDice(); CHECK_EQUAL(15, match->getPlayerPosition(Player3Context::id)); CHECK_EQUAL(av - 25, match->getPlayerMoney(Player3Context::id));
        TLOG("[P3] 1+2 → case 15 loyer gare1 | %d→%d | ✓loyer_gare1\n", av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    p3WaitForMyTurn(mm, mID);
    CHECK(p3GamePoll(100, 20, [&]() { return match->getPropertyOwner(28) == Player2Context::id && match->isPlayerInJail(Player2Context::id); }));
    {
        TLOG("\n[P3] ══ TOUR 12 ══════════════════════════════════════════\n");
        Match::setForcedCard(203);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 1);
        p3RollDice(); CHECK_EQUAL(17, match->getPlayerPosition(Player3Context::id)); CHECK(match->playerHasCard(Player3Context::id, 203));
        TLOG("[P3] 1+1(D) → case 17 carte203 | ✓carte203\n");
        int av = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 5, 6);
        p3RollDice(); CHECK_EQUAL(28, match->getPlayerPosition(Player3Context::id)); CHECK_EQUAL(av - 110, match->getPlayerMoney(Player3Context::id));
        TLOG("[P3] 5+6 → case 28 utility2=110 | %d→%d | ✓loyer_utility2\n", av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 15 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 6, 6);
        p3RollDice(); CHECK_EQUAL(0, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 6+6(D) → case 0 | ✓depart_200\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 3, 6);
        p3RollDice(); CHECK_EQUAL(9, match->getPlayerPosition(Player3Context::id)); CHECK_EQUAL(av + 200 - 8, match->getPlayerMoney(Player3Context::id));
        TLOG("[P3] 3+6 → case 9 loyer rue simple | %d→%d | ✓loyer_rue_simple\n", av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 18 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 3, 3);
        p3RollDice(); CHECK_EQUAL(15, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 3+3(D) → case 15 loyer gare2 | ✓loyer_gare2\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 4);
        p3RollDice(); CHECK_EQUAL(20, match->getPlayerPosition(Player3Context::id)); CHECK_EQUAL(av - 50, match->getPlayerMoney(Player3Context::id));
        TLOG("[P3] 1+4 → parc gratuit | %d→%d | ✓parc_gratuit\n", av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    p3WaitForMyTurn(mm, mID);
    { TLOG("\n[P3] ══ TOUR 21 ══════════════════════════════════════════\n"); Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 5, 5); p3RollDice(); CHECK_EQUAL(10, match->getPlayerPosition(Player3Context::id)); CHECK(match->isPlayerInJail(Player3Context::id)); TLOG("[P3] 5+5(D) → prison | ✓go_to_jail\n"); p3ReadyNextTurn(); }

    p3WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P3] ══ TOUR 24 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        p3UseCard(103); CHECK(!match->isPlayerInJail(Player3Context::id));
        TLOG("[P3] utilise carte103 | ✓sortie_carte\n");
        Match::setForcedCard(204);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 1, 6);
        p3RollDice(); CHECK_EQUAL(17, match->getPlayerPosition(Player3Context::id)); CHECK_EQUAL(av - 15, match->getPlayerMoney(Player3Context::id));
        TLOG("[P3] 1+6 → carte204 | %d→%d | ✓carte204\n", av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    p3WaitForMyTurn(mm, mID);
    CHECK(p3GamePoll(100, 20, [&]() { return match->getPropertyOwner(15) == Player1Context::id && match->getPropertyOwner(25) == Player1Context::id && match->getPropertyOwner(35) == Player1Context::id && match->getPropertyOwner(5) != Player1Context::id; }));
    {
        TLOG("\n[P3] ══ TOUR 27 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 4, 4);
        p3RollDice(); CHECK_EQUAL(25, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 4+4(D) → case 25 loyer gare3 | ✓loyer_gare3\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 4, 6);
        p3RollDice(); CHECK_EQUAL(35, match->getPlayerPosition(Player3Context::id)); CHECK_EQUAL(av - 200, match->getPlayerMoney(Player3Context::id));
        TLOG("[P3] 4+6 → case 35 loyer gare3 | %d→%d | ✓loyer_gare3\n", av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    p3WaitForMyTurn(mm, mID);
    CHECK(p3GamePoll(100, 20, [&]() { return match->getPropertyOwner(5) == Player1Context::id && match->getPropertyOwner(15) == Player1Context::id && match->getPropertyOwner(25) == Player1Context::id && match->getPropertyOwner(35) == Player1Context::id; }));
    {
        TLOG("\n[P3] ══ TOUR 30 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 4, 6);
        p3RollDice(); CHECK_EQUAL(5, match->getPlayerPosition(Player3Context::id)); CHECK_EQUAL(av, match->getPlayerMoney(Player3Context::id));
        TLOG("[P3] 4+6 → case 5 +200 départ -200 gare4 | %d→%d | ✓loyer_gare4\n", av, match->getPlayerMoney(Player3Context::id));
        p3EndTurn(); p3ReadyNextTurn();
    }

    p3WaitForMyTurn(mm, mID);
    CHECK(p3GamePoll(100, 20, [&]() { return match->getPlayerPosition(Player1Context::id) == 27 && match->getPlayerPosition(Player2Context::id) == 35; }));
    {
        TLOG("\n[P3] ══ TOUR 33 ══════════════════════════════════════════\n");
        Match::setForcedCard(202);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 6, 6);
        p3RollDice(); CHECK_EQUAL(17, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 6+6(D) → case 17 carte202 | ✓carte202\n");
        int p1Before = match->getPlayerMoney(Player1Context::id);
        int p2Before = match->getPlayerMoney(Player2Context::id);
        int p3Before = match->getPlayerMoney(Player3Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 4, 6);
        p3RollDice(); CHECK_EQUAL(27, match->getPlayerPosition(Player3Context::id));
        CHECK_EQUAL(p1Before - 200, match->getPlayerMoney(Player1Context::id));
        CHECK_EQUAL(p2Before, match->getPlayerMoney(Player2Context::id));
        CHECK_EQUAL(p3Before + 200, match->getPlayerMoney(Player3Context::id));
        TLOG("[P3] 4+6 → case 27 THIEF vole seulement P1 | ✓THIEF\n");
        p3EndTurn(); p3ReadyNextTurn();
    }

    p3WaitForMyTurn(mm, mID);
    CHECK(p3GamePoll(100, 20, [&]() { return match->getPropertyHouseCount(39) == 3 && match->calculateRent(39) == 1400; }));
    {
        TLOG("\n[P3] ══ TOUR 36 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player3Context::id);
        TLOG("[P3] DEBUG RuePaix owner=%d | houses=%d | rent=%d\n", match->getPropertyOwner(39), match->getPropertyHouseCount(39), match->calculateRent(39));
        TLOG("[P3] Avant T36 | argent=%d | doit payer 1400\n", av);
        CHECK(av < 1400);
        Monopoly::Game::CmdRollDice::setForcedDice(Player3Context::id, 6, 6);
        p3RollDice(); CHECK_EQUAL(39, match->getPlayerPosition(Player3Context::id));
        TLOG("[P3] 6+6(D) → case 39 loyer 1400 | %d→%d | ✓loyer_maison\n", av, match->getPlayerMoney(Player3Context::id));
        CHECK(match->getGameState().getPlayer(Player3Context::id).isBankrupt());
        CHECK(!match->isPlayerActive(Player3Context::id));
        TLOG("[P3] ✓ faillite_p3\n");
    }

    TLOG("\n[P3] FIN | Argent: %d | Faillite: %s\n", match->getPlayerMoney(Player3Context::id), match->getGameState().getPlayer(Player3Context::id).isBankrupt() ? "OUI✓" : "NON✗");
}
