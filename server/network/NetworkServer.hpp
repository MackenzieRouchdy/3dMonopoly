#pragma once

#define ASIO_STANDALONE

#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>
#include <iostream>

class NetworkServer {
private:
    using Server = websocketpp::server<websocketpp::config::asio>;
    Server server;

    void listen();
    void sendToClient();
    void update();

public:
    void run();
    const int PORT = 10000;
};