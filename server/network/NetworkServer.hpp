#pragma once

#define ASIO_STANDALONE

#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>
#include <iostream>
#include <../libs/json/json.hpp> 
#include "MessageParser.hpp"
#include <string>

using json = nlohmann::json;

class NetworkServer {
private:
    using Server = websocketpp::server<websocketpp::config::asio>;
    Server server;
    MessageParser parser;

    void listen();
    void sendToClient();
    void update();
    void configureOnClientConnected();
    void configureOnClientDisconnected();
    void configureOnMessage();

public:
    void run();
    const int PORT = 10000;
};