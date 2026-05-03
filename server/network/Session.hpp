#pragma once

#define ASIO_STANDALONE

#include "websocketpp/config/asio.hpp"
#include "websocketpp/server.hpp"
#include "json.hpp"

using Server = websocketpp::server<websocketpp::config::asio_tls>;
using json = nlohmann::json;
using ConnectionHandle = websocketpp::connection_hdl;

class Session {
private:
    ConnectionHandle hdl;

    bool connected;
    bool intentionalDisconnect = false;

    int userID; // -1 if not authenticated

public:
    Session(ConnectionHandle hdl);

    // Network
    void send(Server& server, json data);
    void setHandle(ConnectionHandle hdl);

    // Connection state
    void setConnected(bool v);
    bool isConnected() const;

    // Disconnect intent
    void setIntentionalDisconnect(bool v);
    bool checkIntentionalDisconnect() const;

    // Auth binding
    void setUserID(int id);
    int getUserID() const;
};