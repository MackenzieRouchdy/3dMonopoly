#include "LogicDispatcher.hpp"
#include "MessageValidator.hpp"
#include "MessageBuilder.hpp"
#include "Player.hpp"
#include "Code.hpp"

LogicDispatcher::LogicDispatcher
    (ThreadSafeQueue& queue, std::vector<IObserver*> obs)
    : queue(queue), obs(obs),
    game(obs), lobby(obs), auth(obs,*MatchManager::getInstance()) {}

void LogicDispatcher::run() {
    while (true) {
        Message msg = queue.pop();

        if (msg.mainID == Codes::MainID::SERVER_PUSH) {
            dispatch(msg);
            continue;
        }

        if (!MessageValidator::validate(msg)) {
            json response = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::BAD_JSON);
            std::vector<int> recipients = { msg.clientID };

            for (IObserver* o : obs) {
                o->update(response, recipients);
            }
        } else
            dispatch(msg);
    }
}

void LogicDispatcher::dispatch(Message msg) {
    json data;
    json response;
    std::vector<int> recipients;

    switch (msg.mainID) {
    case Codes::MainID::AUTHENTIFICATION:
        auth.handler(msg);
        break;

    case Codes::MainID::LOBBY:
        lobby.handler(msg);
        break;

    case Codes::MainID::GAME: {
        game.handler(msg);
        if (Match* match = MatchManager::getInstance()->getMatchByClientID(msg.clientID)) {
            game.autoPlayDisconnected(match);
        }
        break;
    }

    case Codes::MainID::SERVER_PUSH: {
        Match* match = MatchManager::getInstance()->getMatchByClientID(msg.clientID);
        if (match == nullptr) {
            break;
        }

        int eventType = msg.data.at("eventType").get<int>();
        if (eventType == Codes::EventType::PLAYER_DISCONNECTED) {
            match->markPlayerDisconnected(msg.clientID);
        } else if (eventType == Codes::EventType::PLAYER_RECONNECTED) {
            match->markPlayerConnected(msg.clientID);
        }

        recipients = match->getAllClientID();
        response = MessageBuilder::buildServerPush(
            eventType,
            msg.data.at("payload")
        );

        for (IObserver* o : obs) {
            o->update(response, recipients);
        }

        if (match->hasPlayer(msg.clientID) &&
            !match->isPlayerConnected(msg.clientID)) {
            game.autoPlayDisconnected(match);
        }

        break;
    }

    default:
        json response = MessageBuilder::buildError(msg.mainID, msg.subID, Codes::ErrorCode::BAD_JSON);
        std::vector<int> recipients = { msg.clientID };

        for (IObserver* o : obs) {
            o->update(response, recipients);
        }
    }
}
