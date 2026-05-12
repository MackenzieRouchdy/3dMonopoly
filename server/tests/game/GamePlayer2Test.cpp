#include "GamePlayer2Test.hpp"
#include "Player2Context.hpp"
#include "Player1Context.hpp"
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

static bool p2Poll(int maxTries, int msPerTry, std::function<bool()> condition) {
    for (int i = 0; i < maxTries; i++) {
        Player2Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(msPerTry));
        if (condition()) return true;
    }
    return false;
}

static void p2RollDice() {
    Player2Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 1}, {"clientID", Player2Context::id}, {"data", json::object()}};
    Player2Context::c->send(Player2Context::h, msg.dump(), websocketpp::frame::opcode::text);
    CHECK(p2Poll(20, 50, [&]() {
        return Player2Context::lastResponse.contains("subID") &&
               Player2Context::lastResponse["subID"].get<int>() == 1;
    }));
}

static void p2BuyProperty(int propertyID) {
    Player2Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 4}, {"clientID", Player2Context::id}, {"data", {{"propertyID", propertyID}}}};
    Player2Context::c->send(Player2Context::h, msg.dump(), websocketpp::frame::opcode::text);
    CHECK(p2Poll(15, 50, [&]() {
        return Player2Context::lastResponse.contains("subID") &&
               Player2Context::lastResponse["subID"].get<int>() == 4;
    }));
}

static void p2EndTurn() {
    Player2Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 6}, {"clientID", Player2Context::id}, {"data", json::object()}};
    Player2Context::c->send(Player2Context::h, msg.dump(), websocketpp::frame::opcode::text);
    CHECK(p2Poll(15, 50, [&]() {
        return Player2Context::lastResponse.contains("subID") &&
               Player2Context::lastResponse["subID"].get<int>() == 6;
    }));
}

static void p2ReadyNextTurn() {
    size_t idxBefore = Player2Context::messages.size();
    json msg = {{"mainID", 3}, {"subID", 7}, {"clientID", Player2Context::id}, {"data", json::object()}};
    Player2Context::c->send(Player2Context::h, msg.dump(), websocketpp::frame::opcode::text);
    p2Poll(120, 50, [&]() {
        auto& msgs = Player2Context::messages;
        for (size_t i = idxBefore; i < msgs.size(); i++) {
            if (msgs[i].contains("mainID") && msgs[i]["mainID"].get<int>() == 4 &&
                msgs[i]["data"].contains("eventType") &&
                msgs[i]["data"]["eventType"].get<int>() == Codes::EventType::TURN_CHANGED)
                return true;
        }
        return false;
    });
}

static void p2PayJail() {
    Player2Context::lastResponse = json::object();
    json payMsg = {{"mainID", 3}, {"subID", 2}, {"clientID", Player2Context::id}, {"data", {{"method", "pay"}}}};
    Player2Context::c->send(Player2Context::h, payMsg.dump(), websocketpp::frame::opcode::text);
    CHECK(p2Poll(15, 50, [&]() {
        return Player2Context::lastResponse.contains("subID") &&
               Player2Context::lastResponse["subID"].get<int>() == 2;
    }));
}

static void p2WaitForMyTurn(MatchManager* mm, int mID) {
    bool sentReady = false;
    bool myTurn = false;
    for (int i = 0; i < 600; i++) {
        Player2Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        Match* m = mm->getMatchByMatchID(mID);
        if (!m) continue;
        if (m->getCurrentPlayerID() == Player2Context::id &&
            (m->getTurnPhase() == GameState::TurnPhase::BEFORE_ROLL ||
             m->getTurnPhase() == GameState::TurnPhase::JAIL_CHOICE)) {
            sentReady = false;
            myTurn = true;
            break;
        }
        if (m->getCurrentPlayerID() != Player2Context::id &&
            (m->getTurnPhase() == GameState::TurnPhase::WAITING_NEXT_TURN ||
             m->getTurnPhase() == GameState::TurnPhase::WAITING_NEXT_TURN_READY)) {
            if (!sentReady) {
                json msg2 = {{"mainID", 3}, {"subID", 7}, {"clientID", Player2Context::id}, {"data", json::object()}};
                Player2Context::c->send(Player2Context::h, msg2.dump(), websocketpp::frame::opcode::text);
                sentReady = true;
            }
        } else if (m->getCurrentPlayerID() != Player2Context::id &&
                   m->getTurnPhase() != GameState::TurnPhase::WAITING_NEXT_TURN &&
                   m->getTurnPhase() != GameState::TurnPhase::WAITING_NEXT_TURN_READY) {
            sentReady = false;
        }
    }
    CHECK(myTurn);
    Player2Context::lastResponse = json::object();
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}

void runPlayer2GameSequence(std::atomic<int>& sharedMatchID, MatchManager* mm) {
    int mID = sharedMatchID.load();
    if (mID == -1) { TLOG("[P2] ERREUR: Pas de matchID!\n"); return; }
    Match* match = mm->getMatchByMatchID(mID);
    if (!match) { TLOG("[P2] ERREUR: Match introuvable!\n"); return; }

    TLOG("\n┌─────────────────────────────────────────────────────┐\n");
    TLOG("│     JOUEUR 2 (ID=%d, LUCKY) - DEBUT DE PARTIE      │\n", Player2Context::id);
    TLOG("│     Argent initial : 1500                           │\n");
    TLOG("└─────────────────────────────────────────────────────┘\n");

    p2Poll(100, 50, [&]() { return !Player2Context::findEvent(Codes::EventType::TURN_CHANGED).empty(); });
    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    p2WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P2] ══ TOUR 2 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player2Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 5);
        p2RollDice(); CHECK_EQUAL(6, match->getPlayerPosition(Player2Context::id));
        p2BuyProperty(6); CHECK_EQUAL(Player2Context::id, match->getPropertyOwner(6));
        TLOG("[P2] 1+5 → case 6 achat | %d→%d | ✓achat_rue\n", av, match->getPlayerMoney(Player2Context::id));
        p2EndTurn(); p2ReadyNextTurn();
    }

    p2WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P2] ══ TOUR 5 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player2Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 3, 3);
        p2RollDice(); CHECK_EQUAL(12, match->getPlayerPosition(Player2Context::id));
        p2BuyProperty(12); CHECK_EQUAL(Player2Context::id, match->getPropertyOwner(12));
        TLOG("[P2] 3+3(D) → case 12 Eaux | ✓achat_utility ✓LUCKY\n");
        Match::setForcedCard(201);
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 4);
        p2RollDice(); CHECK_EQUAL(17, match->getPlayerPosition(Player2Context::id));
        TLOG("[P2] 1+4 → case 17 carte201 | %d→%d | ✓carte201\n", av, match->getPlayerMoney(Player2Context::id));
        p2EndTurn(); p2ReadyNextTurn();
    }

    p2WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P2] ══ TOUR 8 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player2Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 5, 6);
        p2RollDice(); CHECK_EQUAL(28, match->getPlayerPosition(Player2Context::id));
        p2BuyProperty(28); CHECK_EQUAL(Player2Context::id, match->getPropertyOwner(28));
        TLOG("[P2] 5+6 → case 28 Electricité | %d→%d | ✓achat_utility\n", av, match->getPlayerMoney(Player2Context::id));
        p2EndTurn(); p2ReadyNextTurn();
    }

    p2WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P2] ══ TOUR 11 ══════════════════════════════════════════\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 1);
        p2RollDice(); CHECK_EQUAL(10, match->getPlayerPosition(Player2Context::id)); CHECK(match->isPlayerInJail(Player2Context::id));
        TLOG("[P2] 1+1(D) → case 30 prison | ✓go_to_jail ✓LUCKY\n");
        p2ReadyNextTurn();
    }

    p2WaitForMyTurn(mm, mID);
    { TLOG("\n[P2] ══ TOUR 14 ══ prison 1/3 ══════════════════════════\n"); Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 2); p2RollDice(); CHECK(match->isPlayerInJail(Player2Context::id)); TLOG("[P2] 1+2 → reste prison | ✓rester_prison\n"); p2ReadyNextTurn(); }

    p2WaitForMyTurn(mm, mID);
    { TLOG("\n[P2] ══ TOUR 17 ══ prison 2/3 ══════════════════════════\n"); Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 3); p2RollDice(); CHECK(match->isPlayerInJail(Player2Context::id)); TLOG("[P2] 1+3 → reste prison | ✓rester_prison\n"); p2ReadyNextTurn(); }

    p2WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P2] ══ TOUR 20 ══ prison 3/3 paye 50 ══════════════════\n");
        int av = match->getPlayerMoney(Player2Context::id);
        p2PayJail(); CHECK(!match->isPlayerInJail(Player2Context::id));
        TLOG("[P2] Paye 50 | ✓3tours_prison ✓sortie_paiement\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 3, 6);
        p2RollDice(); CHECK_EQUAL(19, match->getPlayerPosition(Player2Context::id));
        TLOG("[P2] 3+6 → case 19 | %d→%d\n", av, match->getPlayerMoney(Player2Context::id));
        p2EndTurn(); p2ReadyNextTurn();
    }

    p2WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P2] ══ TOUR 23 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player2Context::id);
        Match::setForcedCard(100);
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 2);
        p2RollDice(); CHECK_EQUAL(0, match->getPlayerPosition(Player2Context::id));
        TLOG("[P2] 1+2 → carte100 case 0 | %d→%d | ✓carte100\n", av, match->getPlayerMoney(Player2Context::id));
        p2EndTurn(); p2ReadyNextTurn();
    }

    p2WaitForMyTurn(mm, mID);
    { TLOG("\n[P2] ══ TOUR 26 ══════════════════════════════════════════\n"); Match::setForcedCard(104); Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 6); p2RollDice(); CHECK_EQUAL(10, match->getPlayerPosition(Player2Context::id)); CHECK(match->isPlayerInJail(Player2Context::id)); TLOG("[P2] 1+6 → carte104 prison | ✓carte104\n"); p2ReadyNextTurn(); }

    p2WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P2] ══ TOUR 29 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player2Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 3, 3);
        p2RollDice(); CHECK_EQUAL(16, match->getPlayerPosition(Player2Context::id)); CHECK(!match->isPlayerInJail(Player2Context::id));
        TLOG("[P2] 3+3(D) sortie prison | ✓sortie_double ✓LUCKY\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 5, 6);
        p2RollDice(); CHECK_EQUAL(27, match->getPlayerPosition(Player2Context::id));
        TLOG("[P2] 5+6 → case 27 | %d→%d\n", av, match->getPlayerMoney(Player2Context::id));
        p2EndTurn(); p2ReadyNextTurn();
    }

    p2WaitForMyTurn(mm, mID);
    CHECK(p2Poll(100, 20, [&]() { return match->getPropertyOwner(5) == Player1Context::id && match->getPropertyOwner(15) == Player1Context::id && match->getPropertyOwner(25) == Player1Context::id && match->getPropertyOwner(35) == Player1Context::id; }));
    {
        TLOG("\n[P2] ══ TOUR 32 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player2Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 2, 6);
        p2RollDice(); CHECK_EQUAL(35, match->getPlayerPosition(Player2Context::id));
        TLOG("[P2] 2+6 → case 35 loyer gare4 | %d→%d | ✓loyer_gare4\n", av, match->getPlayerMoney(Player2Context::id));
        p2EndTurn(); p2ReadyNextTurn();
    }

    p2WaitForMyTurn(mm, mID);
    { TLOG("\n[P2] ══ TOUR 35 ══════════════════════════════════════════\n"); int av = match->getPlayerMoney(Player2Context::id); Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 2); p2RollDice(); CHECK_EQUAL(38, match->getPlayerPosition(Player2Context::id)); TLOG("[P2] 1+2 → taxe luxe | %d→%d | ✓taxe_luxe\n", av, match->getPlayerMoney(Player2Context::id)); p2EndTurn(); p2ReadyNextTurn(); }

    p2WaitForMyTurn(mm, mID);
    { TLOG("\n[P2] ══ TOUR 38 ══════════════════════════════════════════\n"); int av = match->getPlayerMoney(Player2Context::id); Match::setForcedCard(202); Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 3); p2RollDice(); CHECK_EQUAL(2, match->getPlayerPosition(Player2Context::id)); TLOG("[P2] 1+3 → carte202 | %d→%d | ✓carte202\n", av, match->getPlayerMoney(Player2Context::id)); p2EndTurn(); p2ReadyNextTurn(); }

    p2WaitForMyTurn(mm, mID);
    { TLOG("\n[P2] ══ TOUR 41 ══════════════════════════════════════════\n"); int av = match->getPlayerMoney(Player2Context::id); Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 2); p2RollDice(); CHECK_EQUAL(5, match->getPlayerPosition(Player2Context::id)); TLOG("[P2] 1+2 → case 5 loyer gare4 | %d→%d | ✓loyer_gare4\n", av, match->getPlayerMoney(Player2Context::id)); p2EndTurn(); p2ReadyNextTurn(); }

    p2WaitForMyTurn(mm, mID);
    { TLOG("\n[P2] ══ TOUR 44 ══════════════════════════════════════════\n"); int av = match->getPlayerMoney(Player2Context::id); Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 4, 6); p2RollDice(); CHECK_EQUAL(15, match->getPlayerPosition(Player2Context::id)); TLOG("[P2] 4+6 → case 15 loyer gare4 | %d→%d | ✓loyer_gare4\n", av, match->getPlayerMoney(Player2Context::id)); p2EndTurn(); p2ReadyNextTurn(); }

    p2WaitForMyTurn(mm, mID);
    { TLOG("\n[P2] ══ TOUR 47 ══════════════════════════════════════════\n"); Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 5, 6); p2RollDice(); CHECK_EQUAL(26, match->getPlayerPosition(Player2Context::id)); TLOG("[P2] 5+6 → case 26\n"); p2EndTurn(); p2ReadyNextTurn(); }

    p2WaitForMyTurn(mm, mID);
    { TLOG("\n[P2] ══ TOUR 50 ══════════════════════════════════════════\n"); int av = match->getPlayerMoney(Player2Context::id); Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 5, 6); p2RollDice(); CHECK_EQUAL(37, match->getPlayerPosition(Player2Context::id)); TLOG("[P2] 5+6 → case 37 loyer monopole | %d→%d | ✓loyer_monopole\n", av, match->getPlayerMoney(Player2Context::id)); p2EndTurn(); p2ReadyNextTurn(); }

    p2WaitForMyTurn(mm, mID);
    CHECK(p2Poll(100, 20, [&]() { return match->getPropertyHouseCount(39) == 3 && match->calculateRent(39) == 1400; }));
    {
        TLOG("\n[P2] ══ TOUR 53 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player2Context::id);
        TLOG("[P2] Avant T53 | argent=%d | doit payer 1400\n", av);
        Monopoly::Game::CmdRollDice::setForcedDice(Player2Context::id, 1, 1);
        p2RollDice(); CHECK_EQUAL(39, match->getPlayerPosition(Player2Context::id));
        TLOG("[P2] 1+1(D) → case 39 loyer 1400 | %d→%d | ✓loyer_maison\n", av, match->getPlayerMoney(Player2Context::id));
        CHECK(match->getGameState().getPlayer(Player2Context::id).isBankrupt());
        CHECK(!match->isPlayerActive(Player2Context::id));
        TLOG("[P2] ✓ faillite_p2\n");
    }

    TLOG("\n[P2] FIN | Argent: %d | Faillite: %s\n", match->getPlayerMoney(Player2Context::id), match->getGameState().getPlayer(Player2Context::id).isBankrupt() ? "OUI✓" : "NON✗");
}
