#include "CmdStartGame.hpp"
#include "MessageBuilder.hpp"
#include "Code.hpp"
#include "IPlayer.hpp"
#include <iostream>

namespace Monopoly::Lobby {

    void CmdStartGame::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        std::cout << "[CmdStartGame] Client "
                  << msg.clientID
                  << " requested to start the game."
                  << std::endl;

        try {
            /*
                Chaque joueur envoie START_GAME quand il est prêt à démarrer.
                Quand tous les joueurs sont prêts, on lance réellement la partie.
            */
            match->setPlayerReadyToStartGame(msg.clientID);

            if (match->areAllPlayersReadyToPlay()) {
                std::cout << "[CmdStartGame] ALL players are ready. Starting game!" << std::endl;

                match->start();

                /*
                    Important :
                    au début de partie, currentPlayerID vaut normalement -1.
                    Donc nextTurn() doit sélectionner le premier joueur du match,
                    c'est-à-dire P1 / owner / premier joueur ajouté.
                */
                match->nextTurn();
                match->beginTurn();

                json payload = {
                    {"currentClientID", match->getCurrentPlayerID()}
                };

                json responseServerPush = MessageBuilder::buildServerPush(
                    Codes::EventType::TURN_CHANGED,
                    payload
                );

                std::vector<int> allPlayers = match->getAllClientID();

                for (IObserver* o : obs) {
                    o->update(responseServerPush, allPlayers);
                }
            }

        } catch (const std::exception& e) {
            std::cout << "EXCEPTION START GAME: " << e.what() << std::endl;

            json errorResponse = MessageBuilder::buildError(
                msg.mainID,
                msg.subID,
                Codes::ErrorCode::IMPOSSIBLE_TO_LAUNCH
            );

            std::vector<int> asker = {msg.clientID};

            for (IObserver* o : obs) {
                o->update(errorResponse, asker);
            }
        }
    }

    void CmdStartGame::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdStartGame cmd;
        cmd.execute(match, msg, obs);
    }

}
