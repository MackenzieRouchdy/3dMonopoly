#pragma once

#define ASIO_STANDALONE

#include "websocketpp/config/asio_no_tls.hpp"
#include "websocketpp/server.hpp"
#include "json.hpp"
#include "Session.hpp"

using json = nlohmann::json;
using ConnectionHandle = websocketpp::connection_hdl;

class Session {
private:
    ConnectionHandle hdl;

public:
    void send(json data);
};
