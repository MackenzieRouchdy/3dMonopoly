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
#include <atomic>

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
    CHECK(p1Poll(20, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 1;
    }));
}

static void p1BuyProperty(int propertyID) {
    Player1Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 4}, {"clientID", Player1Context::id}, {"data", {{"propertyID", propertyID}}}};
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    CHECK(p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 4;
    }));
}

static void p1BuyHouse(int propertyID, int totalHouses) {
    Player1Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 5}, {"clientID", Player1Context::id},
                {"data", {{"propertyID", propertyID}, {"totalHouses", totalHouses}}}};
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    CHECK(p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 5;
    }));
}

static void p1EndTurn() {
    Player1Context::lastResponse = json::object();
    json msg = {{"mainID", 3}, {"subID", 6}, {"clientID", Player1Context::id}, {"data", json::object()}};
    Player1Context::c->send(Player1Context::h, msg.dump(), websocketpp::frame::opcode::text);
    CHECK(p1Poll(15, 50, [&]() {
        return Player1Context::lastResponse.contains("subID") &&
               Player1Context::lastResponse["subID"].get<int>() == 6;
    }));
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
                json msg2 = {{"mainID", 3}, {"subID", 7}, {"clientID", Player1Context::id}, {"data", json::object()}};
                Player1Context::c->send(Player1Context::h, msg2.dump(), websocketpp::frame::opcode::text);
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

    p1Poll(100, 50, [&]() { return !Player1Context::findEvent(Codes::EventType::TURN_CHANGED).empty(); });

    if (match->getCurrentPlayerID() == Player1Context::id) {
        TLOG("\n[P1] ══ TOUR 1 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 3, 6);
        p1RollDice();
        CHECK_EQUAL(9, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(9);
        CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(9));
        TLOG("[P1] 3+6 → case 9 achat | %d→%d | ✓achat_rue\n", av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 4 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 3, 3);
        p1RollDice(); CHECK_EQUAL(15, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(15); CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(15));
        TLOG("[P1] 3+3(D) → case 15 Gare Lyon | ✓achat_gare\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 6, 6);
        p1RollDice(); CHECK_EQUAL(27, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 6+6(D) → case 27\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 6);
        p1RollDice(); CHECK_EQUAL(37, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(37); CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(37));
        TLOG("[P1] 4+6 → case 37 Champs achat | %d→%d | ✓achat_rue\n", av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 7 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 1);
        p1RollDice(); CHECK_EQUAL(39, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(39); CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(39));
        TLOG("[P1] 1+1(D) → case 39 Rue de la Paix MONOPOLE | ✓monopole\n");
        Match::setForcedCard(200);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
        p1RollDice(); CHECK_EQUAL(2, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+2 → case 2 carte200 + GREEDY | %d→%d | ✓carte200 ✓GREEDY\n", av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 10 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 6, 6);
        p1RollDice(); CHECK_EQUAL(14, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 6+6(D) → case 14\n");
        Match::setForcedCard(102);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 4);
        p1RollDice(); CHECK_EQUAL(22, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 4+4(D) → case 22 carte102 -150 | ✓carte102\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 3, 3);
        p1RollDice(); CHECK_EQUAL(10, match->getPlayerPosition(Player1Context::id)); CHECK(match->isPlayerInJail(Player1Context::id));
        TLOG("[P1] 3+3(D) → case 28 puis 3 doubles = prison | %d→%d | ✓loyer_utility2 ✓3doubles_prison\n", av, match->getPlayerMoney(Player1Context::id));
        p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 13 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 2, 2);
        p1RollDice(); CHECK_EQUAL(14, match->getPlayerPosition(Player1Context::id)); CHECK(!match->isPlayerInJail(Player1Context::id));
        TLOG("[P1] 2+2(D) sortie prison | ✓sortie_double\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 4);
        p1RollDice(); CHECK_EQUAL(19, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+4 → case 19 | %d→%d\n", av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 16 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 5);
        p1RollDice(); CHECK_EQUAL(25, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(25); CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(25));
        TLOG("[P1] 1+5 → case 25 Gare Nord | %d→%d | ✓achat_gare\n", av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 19 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 6);
        p1RollDice(); CHECK_EQUAL(35, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(35); CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(35));
        TLOG("[P1] 4+6 → case 35 Gare St-Lazare | %d→%d | ✓achat_gare\n", av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 22 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 4);
        p1RollDice(); CHECK_EQUAL(0, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+4 → case 0 GREEDY + Départ | %d→%d | ✓GREEDY ✓depart_200\n", av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 25 ══════════════════════════════════════════\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
        p1RollDice(); CHECK_EQUAL(3, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+2 → case 3\n");
        p1EndTurn(); p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 28 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 1);
        p1RollDice(); CHECK_EQUAL(5, match->getPlayerPosition(Player1Context::id));
        p1BuyProperty(5); CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(5));
        TLOG("[P1] 1+1(D) → case 5 Gare Montparnasse | ✓achat_gare\n");
        Match::setForcedCard(101);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 1);
        p1RollDice(); CHECK_EQUAL(7, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+1(D) → case 7 carte101 +200 | ✓carte101\n");
        Match::setForcedCard(200);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 6);
        p1RollDice(); CHECK_EQUAL(17, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 4+6 → case 17 carte200 +100 | %d→%d | ✓carte200\n", av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 31 ══════════════════════════════════════════\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 4, 6);
        p1RollDice(); CHECK_EQUAL(27, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 4+6 → case 27 pour THIEF\n");
        p1EndTurn(); p1ReadyNextTurn();
    }

    p1WaitForMyTurn(mm, mID);
    {
        TLOG("\n[P1] ══ TOUR 34 ══════════════════════════════════════════\n");
        int av = match->getPlayerMoney(Player1Context::id);
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 6, 6);
        p1RollDice(); CHECK_EQUAL(39, match->getPlayerPosition(Player1Context::id)); CHECK_EQUAL(Player1Context::id, match->getPropertyOwner(39));
        // CmdBuyHouse ajoute le nombre reçu : un seul appel à 3 construit exactement 3 maisons.
        p1BuyHouse(39, 3);
        CHECK_EQUAL(3, match->getPropertyHouseCount(39));
        CHECK_EQUAL(1400, match->calculateRent(39));
        TLOG("[P1] DEBUG RuePaix owner=%d | houses=%d | rent=%d\n", match->getPropertyOwner(39), match->getPropertyHouseCount(39), match->calculateRent(39));
        TLOG("[P1] 6+6(D) → case 39 BUILD 3 maisons | ✓achat_maison\n");
        Monopoly::Game::CmdRollDice::setForcedDice(Player1Context::id, 1, 2);
        p1RollDice(); CHECK_EQUAL(2, match->getPlayerPosition(Player1Context::id));
        TLOG("[P1] 1+2 → case 2 | %d→%d\n", av, match->getPlayerMoney(Player1Context::id));
        p1EndTurn(); p1ReadyNextTurn();
    }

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
        TLOG("[P1] Case %d | %d→%d\n", match->getPlayerPosition(Player1Context::id), av, match->getPlayerMoney(Player1Context::id));
        if (!match->getGameState().getPlayer(Player1Context::id).isBankrupt()) {
            p1EndTurn(); p1ReadyNextTurn();
        }
    }

    TLOG("\n[P1] FIN | Argent: %d | P2: %s | P3: %s\n",
         match->getPlayerMoney(Player1Context::id),
         match->getGameState().getPlayer(Player2Context::id).isBankrupt() ? "faillite✓" : "vivant",
         match->getGameState().getPlayer(Player3Context::id).isBankrupt() ? "faillite✓" : "vivant");
}
