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

using json = nlohmann::json;
using Server = websocketpp::server<websocketpp::config::asio>;

class NetworkServer : IObserver {
private:
    Server server;
    MessageParser parser;
    ThreadSafeQueue& queueRef;
    uint16_t port;

    void listen();
    void sendToClient();
    void update();
    void configureOnClientConnected();
    void configureOnClientDisconnected();
    void configureOnMessage();

public:
    NetworkServer(ThreadSafeQueue& queue, uint16_t serverPort) 
        : queueRef(queue), port(port) {}
    void run();
    void update(json data, std::vector<int> recipients) override;
};
