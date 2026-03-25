#include "Session.hpp"
#include <iostream>

Session::Session(ConnectionHandle hdl) : hdl(hdl) {}

void Session::enqueueMessage(ThreadSafeQueue& queue, const json& rawData) {
    Message m(rawData["mainID"], rawData["subID"], rawData["data"]);
    queue.push(m);
}

void Session::send(Server& server, json data) {
    // Convert the JSON object into a string
    std::string payload = data.dump();

    // error code
    websocketpp::lib::error_code ec;

    // send the message
    server.send(hdl, payload, websocketpp::frame::opcode::text, ec);

    if (ec) {
        std::cout << "send a échoué" << ec.message() << '\n';
    }
}
