#include "GameController.hpp"
#include "MessageBuilder.hpp"
#include "MatchManager.hpp"
#include "Game/CmdRollDice.hpp"
#include "Game/CmdGetOutJail.hpp"
#include "Game/CmdUseCard.hpp"
#include "Game/CmdBuyProprety.hpp"
#include "Game/CmdBuyHouse.hpp"
#include "Game/CmdEndTurn.hpp"
#include "Game/CmdReadyNextTurn.hpp"
#include <vector>
#include <iostream>

// ─────────────────────────────────────────────────────────────────────
// Fonctions wrapper statiques
// Chaque fonction crée la commande correspondante et appelle execute()
//
// Pourquoi des wrappers ?
// Les commandes utilisent execute(Match& match, ...)  → référence
// Le tableau handlers attend  (Match*, ...)           → pointeur
// Le wrapper fait le pont entre les deux
// ─────────────────────────────────────────────────────────────────────

// subID=1 — ROLL_DICE
// Le joueur lance les dés
static void cmdRollDice(Match* match, const Message& msg,
                        std::vector<IObserver*> obs) {
    // Vérifier que le match existe
    if (match == nullptr) {
        std::cerr << "[GameController] ROLL_DICE: Joueur pas dans une partie\n";
        json error = MessageBuilder::buildError(3, 1, 3, "Vous n'etes pas dans une partie");
        std::vector<int> sender = {msg.clientID};
        for (IObserver* o : obs) o->update(error, sender);
        return;
    }

    // Créer la commande et l'exécuter
    // *match convertit le pointeur Match* en référence Match&
    Monopoly::Game::CmdRollDice cmd;
    cmd.execute(*match, msg, obs);
}

// ─────────────────────────────────────────────────────────────────────

// subID=2 — GET_OUT_JAIL
// Le joueur veut sortir de prison
static void cmdGetOutJail(Match* match, const Message& msg,
                          std::vector<IObserver*> obs) {
    if (match == nullptr) {
        std::cerr << "[GameController] GET_OUT_JAIL: Joueur pas dans une partie\n";
        json error = MessageBuilder::buildError(3, 2, 3, "Vous n'etes pas dans une partie");
        std::vector<int> sender = {msg.clientID};
        for (IObserver* o : obs) o->update(error, sender);
        return;
    }

    Monopoly::Game::CmdGetOutJail cmd;
    cmd.execute(*match, msg, obs);
}

// ─────────────────────────────────────────────────────────────────────

// subID=3 — USE_CARD
// Le joueur utilise une carte Chance ou Communauté
static void cmdUseCard(Match* match, const Message& msg,
                       std::vector<IObserver*> obs) {
    if (match == nullptr) {
        std::cerr << "[GameController] USE_CARD: Joueur pas dans une partie\n";
        json error = MessageBuilder::buildError(3, 3, 3, "Vous n'etes pas dans une partie");
        std::vector<int> sender = {msg.clientID};
        for (IObserver* o : obs) o->update(error, sender);
        return;
    }

    Monopoly::Game::CmdUseCard cmd;
    cmd.execute(*match, msg, obs);
}

// ─────────────────────────────────────────────────────────────────────

// subID=4 — BUY_PROPERTY
// Le joueur achète une propriété
static void cmdBuyProperty(Match* match, const Message& msg,
                           std::vector<IObserver*> obs) {
    if (match == nullptr) {
        std::cerr << "[GameController] BUY_PROPERTY: Joueur pas dans une partie\n";
        json error = MessageBuilder::buildError(3, 4, 3, "Vous n'etes pas dans une partie");
        std::vector<int> sender = {msg.clientID};
        for (IObserver* o : obs) o->update(error, sender);
        return;
    }

    Monopoly::Game::CmdBuyProprety cmd;
    cmd.execute(*match, msg, obs);
}

// ─────────────────────────────────────────────────────────────────────

// subID=5 — BUY_HOUSE
// Le joueur achète une maison sur une propriété
static void cmdBuyHouse(Match* match, const Message& msg,
                        std::vector<IObserver*> obs) {
    if (match == nullptr) {
        std::cerr << "[GameController] BUY_HOUSE: Joueur pas dans une partie\n";
        json error = MessageBuilder::buildError(3, 5, 3, "Vous n'etes pas dans une partie");
        std::vector<int> sender = {msg.clientID};
        for (IObserver* o : obs) o->update(error, sender);
        return;
    }

    Monopoly::Game::CmdBuyHouse cmd;
    cmd.execute(*match, msg, obs);
}

// ─────────────────────────────────────────────────────────────────────

// subID=6 — END_TURN
// Le joueur termine son tour
static void cmdEndTurn(Match* match, const Message& msg,
                       std::vector<IObserver*> obs) {
    if (match == nullptr) {
        std::cerr << "[GameController] END_TURN: Joueur pas dans une partie\n";
        json error = MessageBuilder::buildError(3, 6, 3, "Vous n'etes pas dans une partie");
        std::vector<int> sender = {msg.clientID};
        for (IObserver* o : obs) o->update(error, sender);
        return;
    }

    Monopoly::Game::CmdEndTurn cmd;
    cmd.execute(*match, msg, obs);
}

// ─────────────────────────────────────────────────────────────────────

// subID=7 — READY_NEXT_TURN
// Le joueur confirme qu'il est prêt pour le prochain tour
static void cmdReadyNextTurn(Match* match, const Message& msg,
                             std::vector<IObserver*> obs) {
    if (match == nullptr) {
        std::cerr << "[GameController] READY_NEXT_TURN: Joueur pas dans une partie\n";
        json error = MessageBuilder::buildError(3, 7, 3, "Vous n'etes pas dans une partie");
        std::vector<int> sender = {msg.clientID};
        for (IObserver* o : obs) o->update(error, sender);
        return;
    }

    Monopoly::Game::CmdReadyNextTurn cmd;
    cmd.execute(*match, msg, obs);
}

// ─────────────────────────────────────────────────────────────────────
// Constructeur — branche les fonctions dans le tableau handlers
// ─────────────────────────────────────────────────────────────────────

GameController::GameController(IObserver& obs) : IController(obs) {
    // Tableau de 10 cases toutes à nullptr par défaut
    handlers.resize(10, nullptr);

    // On branche chaque wrapper à son subID
    handlers[1] = cmdRollDice;      // subID=1 → ROLL_DICE
    handlers[2] = cmdGetOutJail;    // subID=2 → GET_OUT_JAIL
    handlers[3] = cmdUseCard;       // subID=3 → USE_CARD
    handlers[4] = cmdBuyProperty;   // subID=4 → BUY_PROPERTY
    handlers[5] = cmdBuyHouse;      // subID=5 → BUY_HOUSE
    handlers[6] = cmdEndTurn;       // subID=6 → END_TURN
    handlers[7] = cmdReadyNextTurn; // subID=7 → READY_NEXT_TURN
}

// ─────────────────────────────────────────────────────────────────────
// handler() — point d'entrée appelé par LogicDispatcher
// ─────────────────────────────────────────────────────────────────────

void GameController::handler(const Message& msg) {

    // 1. Vérifier que le subID est valide
    if (msg.subID < 0 || msg.subID >= (int)handlers.size()) {
        std::cerr << "[GameController] SubID hors limites: " << msg.subID << "\n";
        return;
    }

    // 2. Récupérer la fonction correspondante
    commandFunc func = handlers[msg.subID];

    // 3. Vérifier que la fonction existe
    if (func == nullptr) {
        std::cerr << "[GameController] SubID non implémenté: " << msg.subID << "\n";
        return;
    }

    // 4. Préparer la liste des observers
    //    obs = NetworkServer passé au constructeur
    std::vector<IObserver*> obsList = {&obs};

    // 5. Trouver le match du joueur via MatchManager
    //    Contrairement à LobbyController, ici currentMatch
    //    NE PEUT PAS être nullptr — le joueur doit être dans une partie
    MatchManager* mm = MatchManager::getInstance();
    Match* currentMatch = mm->getMatchByClientID(msg.clientID);

    // 6. Appeler la fonction
    func(currentMatch, msg, obsList);
}