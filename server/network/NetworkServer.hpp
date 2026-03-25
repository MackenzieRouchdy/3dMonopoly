#pragma once

#define ASIO_STANDALONE

#include <iostream>
#include <string>
#include "websocketpp/config/asio_no_tls.hpp"
#include "websocketpp/server.hpp"
#include "json.hpp"
#include "MessageParser.hpp"
#include "ThreadSafeQueue.hpp"
#include "IObserver.hpp"
#include "SessionManager.hpp"

using json = nlohmann::json;
using Server = websocketpp::server<websocketpp::config::asio>;

class NetworkServer : public IObserver {
private:
    Server server;
    MessageParser parser;
    ThreadSafeQueue& queue;
    uint16_t port;
    SessionManager sessionManager;

    void listen();
    void sendToClient();
    void configureOnClientConnected();
    void configureOnClientDisconnected();
    void configureOnMessage();

public:
    NetworkServer(ThreadSafeQueue& queue, uint16_t serverPort) 
        : queue(queue), port(serverPort) {}
    void run();
    void update(json data, std::vector<int> recipients) override;
};
