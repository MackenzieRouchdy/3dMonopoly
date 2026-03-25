#pragma once

#define ASIO_STANDALONE

#include "websocketpp/config/asio_no_tls.hpp"
#include "websocketpp/server.hpp"
#include "json.hpp"
#include "Session.hpp"
#include "ThreadSafeQueue.hpp"

using Server = websocketpp::server<websocketpp::config::asio>;
using json = nlohmann::json;
using ConnectionHandle = websocketpp::connection_hdl;

class Session {
private:
    ConnectionHandle hdl;

public:
    Session(ConnectionHandle hdl);
    ~Session() = default;

    void enqueueMessage(ThreadSafeQueue& queue, const json& data);
    void send(Server& server, json data);
};
