#include "Session.hpp"
#include <iostream>

Session::Session(ConnectionHandle hdl)
    : hdl(hdl),
      connected(true),
      intentionalDisconnect(false),
      userID(-1) {}

void Session::send(Server& server, json data) {
    std::string payload = data.dump();

    websocketpp::lib::error_code ec;

    server.send(hdl, payload, websocketpp::frame::opcode::text, ec);

    if (ec) {
        std::cout << "send a échoué: " << ec.message() << '\n';
    }
}

void Session::setHandle(ConnectionHandle hdl) {
    this->hdl = hdl;
}

void Session::setConnected(bool v) {
    connected = v;
}

bool Session::isConnected() const {
    return connected;
}

void Session::setIntentionalDisconnect(bool v) {
    intentionalDisconnect = v;
}

bool Session::checkIntentionalDisconnect() const {
    return intentionalDisconnect;
}

void Session::setUserID(int id) {
    userID = id;
}

int Session::getUserID() const {
    return userID;
}