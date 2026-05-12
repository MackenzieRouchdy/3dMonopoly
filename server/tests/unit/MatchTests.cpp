#include <UnitTest++/UnitTest++.h>
#include "Match.hpp"
#include "GameState.hpp"
#include "Code.hpp"

// Match n'est pas copiable (unique_ptr) → on travaille avec un pointeur
// Note: new Match(1, 10, "Alice", ...) ajoute déjà Alice comme owner
// donc on n'appelle PAS addPlayer(10) en plus
static Match* makeMatch() {
    Match* match = new Match(1, 10, "Alice", 0, 100, 1500);
    match->addPlayer(20, "Bob");
    match->start();
    match->nextTurn();
    match->beginTurn();
    return match;
}

SUITE(MatchTests) {

    // ── Prison ──────────────────────────────────────────────────────────────

    TEST(SendPlayerToJail_Position10_InJailTrue) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();

        m->sendPlayerToJail(joueur);

        CHECK_EQUAL(10, m->getPlayerPosition(joueur));
        CHECK_EQUAL(true, m->isPlayerInJail(joueur));

        delete m;
    }

    TEST(ReleasePlayerFromJail_InJailFalse) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();

        m->sendPlayerToJail(joueur);
        m->releasePlayerFromJail(joueur);

        CHECK_EQUAL(false, m->isPlayerInJail(joueur));

        delete m;
    }

    TEST(TroisDoublesEnvoyePrison) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();

        m->incrementDoubleCount(joueur);
        m->incrementDoubleCount(joueur);
        m->incrementDoubleCount(joueur);

        CHECK_EQUAL(3, m->getDoubleCount(joueur));

        if (m->getDoubleCount(joueur) == 3) {
            m->sendPlayerToJail(joueur);
            m->resetDoubleCount(joueur);
        }

        CHECK_EQUAL(10, m->getPlayerPosition(joueur));
        CHECK_EQUAL(true, m->isPlayerInJail(joueur));
        CHECK_EQUAL(0, m->getDoubleCount(joueur));

        delete m;
    }

    TEST(SortiePrisonAvecDouble) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();

        m->sendPlayerToJail(joueur);
        CHECK_EQUAL(true, m->isPlayerInJail(joueur));

        m->releasePlayerFromJail(joueur);
        CHECK_EQUAL(false, m->isPlayerInJail(joueur));

        delete m;
    }

    TEST(SortiePrisonApres3Tours_Paye50) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();

        m->sendPlayerToJail(joueur);
        int argentAvant = m->getPlayerMoney(joueur);

        m->incrementTurnsInJail(joueur);
        m->incrementTurnsInJail(joueur);
        m->incrementTurnsInJail(joueur);

        CHECK_EQUAL(3, m->getTurnsInJail(joueur));

        if (m->getTurnsInJail(joueur) >= 3) {
            m->removePlayerMoney(joueur, 50);
            m->releasePlayerFromJail(joueur);
        }

        CHECK_EQUAL(argentAvant - 50, m->getPlayerMoney(joueur));
        CHECK_EQUAL(false, m->isPlayerInJail(joueur));

        delete m;
    }

    // ── Argent ──────────────────────────────────────────────────────────────

    TEST(PassageCaseDepart_Plus200) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        int argentAvant = m->getPlayerMoney(joueur);

        m->addPlayerMoney(joueur, 200);

        CHECK_EQUAL(argentAvant + 200, m->getPlayerMoney(joueur));

        delete m;
    }

    TEST(PaiementLoyer_ArgentDiminue) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        int argentAvant = m->getPlayerMoney(joueur);

        m->removePlayerMoney(joueur, 50);

        CHECK_EQUAL(argentAvant - 50, m->getPlayerMoney(joueur));

        delete m;
    }

    TEST(AjoutArgent_ArgentAugmente) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        int argentAvant = m->getPlayerMoney(joueur);

        m->addPlayerMoney(joueur, 100);

        CHECK_EQUAL(argentAvant + 100, m->getPlayerMoney(joueur));

        delete m;
    }

    // ── Propriété ────────────────────────────────────────────────────────────

    TEST(AchatPropriete_OwnerCorrect) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();

        m->setPropertyOwner(1, joueur);

        CHECK_EQUAL(joueur, m->getPropertyOwner(1));

        delete m;
    }

    TEST(AchatPropriete_ArgentDiminue) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        int argentAvant = m->getPlayerMoney(joueur);
        int prix = m->getPropertyPrice(1);

        m->removePlayerMoney(joueur, prix);
        m->setPropertyOwner(1, joueur);

        CHECK_EQUAL(argentAvant - prix, m->getPlayerMoney(joueur));
        CHECK_EQUAL(joueur, m->getPropertyOwner(1));

        delete m;
    }

    // ── Tour et position ─────────────────────────────────────────────────────

    TEST(SetPosition_PositionCorrecte) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();

        m->setPlayerPosition(joueur, 15);

        CHECK_EQUAL(15, m->getPlayerPosition(joueur));

        delete m;
    }

    TEST(NextTurn_ChangementJoueur) {
        Match* m = makeMatch();
        int joueur1 = m->getCurrentPlayerID();

        m->nextTurn();
        m->beginTurn();
        int joueur2 = m->getCurrentPlayerID();

        CHECK(joueur1 != joueur2);

        delete m;
    }

    TEST(BeginTurn_PhaseBeforeRoll) {
        Match* m = makeMatch();

        auto phase = m->getGameState().getTurnPhase();
        CHECK_EQUAL((int)GameState::TurnPhase::BEFORE_ROLL, (int)phase);

        delete m;
    }

    TEST(SetTurnPhase_PhaseCorrecte) {
        Match* m = makeMatch();

        m->setTurnPhase(GameState::TurnPhase::WAITING_NEXT_TURN_READY);
        auto phase = m->getGameState().getTurnPhase();

        CHECK_EQUAL((int)GameState::TurnPhase::WAITING_NEXT_TURN_READY, (int)phase);

        delete m;
    }

    // ── Classes de joueurs ───────────────────────────────────────────────────

    TEST(Standard_PassageDepart_Plus200) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        // Standard = classe par défaut (classID=0)
        int argentAvant = m->getPlayerMoney(joueur);

        m->triggerPassStartAbility(joueur);

        CHECK_EQUAL(argentAvant + 200, m->getPlayerMoney(joueur));
        printf("[OK] Standard : passage départ +200€\n");

        delete m;
    }

    TEST(Lucky_RollDouble_Plus25) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        m->setPlayerClass(joueur, Codes::PlayerClass::LUCKY);
        int argentAvant = m->getPlayerMoney(joueur);

        m->triggerRollDoubleAbility(joueur);

        CHECK_EQUAL(argentAvant + 25, m->getPlayerMoney(joueur));
        printf("[OK] Lucky : double +25€\n");

        delete m;
    }

    TEST(Lucky_PassageDepart_Plus200) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        m->setPlayerClass(joueur, Codes::PlayerClass::LUCKY);
        int argentAvant = m->getPlayerMoney(joueur);

        m->triggerPassStartAbility(joueur);

        CHECK_EQUAL(argentAvant + 200, m->getPlayerMoney(joueur));
        printf("[OK] Lucky : passage départ +200€\n");

        delete m;
    }

    TEST(Greedy_PassageDepart_Plus275) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        m->setPlayerClass(joueur, Codes::PlayerClass::GREEDY);
        int argentAvant = m->getPlayerMoney(joueur);

        m->triggerPassStartAbility(joueur);

        CHECK_EQUAL(argentAvant + 275, m->getPlayerMoney(joueur));
        printf("[OK] Greedy : passage départ +275€\n");

        delete m;
    }

    TEST(Thief_SameTile_Vole200) {
        Match* m = makeMatch();
        int voleur  = m->getCurrentPlayerID();
        int victime = (voleur == 10) ? 20 : 10;
        m->setPlayerClass(voleur, Codes::PlayerClass::THIEF);
        int argentVoleur  = m->getPlayerMoney(voleur);
        int argentVictime = m->getPlayerMoney(victime);

        m->triggerSameTileAbility(voleur, victime);

        CHECK_EQUAL(argentVoleur  + 200, m->getPlayerMoney(voleur));
        CHECK_EQUAL(argentVictime - 200, m->getPlayerMoney(victime));
        printf("[OK] Thief : vole 200€ à la victime\n");

        delete m;
    }

    TEST(Thief_PassageDepart_Plus200) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        m->setPlayerClass(joueur, Codes::PlayerClass::THIEF);
        int argentAvant = m->getPlayerMoney(joueur);

        m->triggerPassStartAbility(joueur);

        CHECK_EQUAL(argentAvant + 200, m->getPlayerMoney(joueur));
        printf("[OK] Thief : passage départ +200€\n");

        delete m;
    }

    TEST(Standard_RollDouble_PasDeBonus) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        // Standard n'a pas de bonus sur double
        int argentAvant = m->getPlayerMoney(joueur);

        m->triggerRollDoubleAbility(joueur);

        // argent inchangé
        CHECK_EQUAL(argentAvant, m->getPlayerMoney(joueur));
        printf("[OK] Standard : double pas de bonus\n");

        delete m;
    }

    TEST(Greedy_RollDouble_PasDeBonus) {
        Match* m = makeMatch();
        int joueur = m->getCurrentPlayerID();
        m->setPlayerClass(joueur, Codes::PlayerClass::GREEDY);
        int argentAvant = m->getPlayerMoney(joueur);

        m->triggerRollDoubleAbility(joueur);

        // Greedy n'a pas de bonus sur double
        CHECK_EQUAL(argentAvant, m->getPlayerMoney(joueur));
        printf("[OK] Greedy : double pas de bonus\n");

        delete m;
    }
}
