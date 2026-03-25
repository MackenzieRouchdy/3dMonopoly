#include "NetworkServer.hpp"

void NetworkServer::configureOnClientConnected() {
    server.set_open_handler([](websocketpp::connection_hdl handler) {
        std::cout << "Client connecté\n";

        // Create a new Session
        sessionManager.addNewSession(handler);
    });
}

void NetworkServer::configureOnClientDisconnected() {
    server.set_close_handler([](websocketpp::connection_hdl handler) {
        std::cout << "Client deconnecté\n";

        // Delete the session
        sessionManager.removeSessionByHandle(handler);
    });
}

void NetworkServer::configureOnMessage() {
    server.set_message_handler([this](websocketpp::connection_hdl hdl, Server::message_ptr msg) {
        
        std::cout << "Reçu: " << msg->get_payload() << '\n';

        std::string payload = msg->get_payload();

        websocketpp::lib::error_code ec;
        server.send(hdl, msg->get_payload(), msg->get_opcode(), ec);

        if (ec) {
            std::cout << "send a échoué" << ec.message() << '\n';
        }
    });
}

void NetworkServer::listen() {
    server.listen(port);
}

void NetworkServer::sendToClient() {
    ;
}

void NetworkServer::update(json data, std::vector<int> recipients) {
    ;
}

void NetworkServer::run() {
    server.init_asio();

    configureOnClientConnected();
    configureOnClientDisconnected();   
    configureOnMessage(); 

    listen();    
    
    server.start_accept();
    std::cout << "listening sur port: " << port << "\n";

    server.run();
}
