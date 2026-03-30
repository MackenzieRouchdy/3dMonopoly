#include "NetworkServer.hpp"

#include "MessageBuilder.hpp"
#include "MessageParser.hpp"
#include "Message.hpp"

void NetworkServer::configureOnClientConnected() {
    server.set_open_handler([this](websocketpp::connection_hdl handler) {
        std::cout << "Client connecté\n";

        // Create a new Session
        int clientID = sessionManager.addNewSession(handler);

        // Json data
        json data = MessageBuilder::buildResponse(1, 2, false, {"clientID", clientID});

        // Send the ID to Client
        Session* clientSession = sessionManager.getSession(clientID);
        if (clientSession)
            clientSession->send(server, data);
    });
}

void NetworkServer::configureOnClientDisconnected() {
    server.set_close_handler([this](websocketpp::connection_hdl handler) {
        std::cout << "Client deconnecté\n";

        // Delete the session
        sessionManager.removeSessionByHandle(handler);
    });
}

void NetworkServer::configureOnMessage() {
    server.set_message_handler([this](websocketpp::connection_hdl hdl, Server::message_ptr msg) {

        try {
            // rawdata
            std::string rawdata = msg->get_payload();

            // Client id
            int clientID = sessionManager.getClientID(hdl);
            if (clientID == -1) return;

            // Conversion into the class Message
            Message m = MessageParser::parse(rawdata, clientID);

            // Push the message in the queue
            queue.push(m);
        } catch (const std::exception& e ) {
            std::cerr << "Message rejeté: " << e.what() << "\n";
        }
        
    });
}

void NetworkServer::update(const json data, std::vector<int> recipients) {
    for (int clientID : recipients) {
        Session* session = sessionManager.getSession(clientID);

        if (!session) {
            std::cerr << "Session pas trouvé pour: " << clientID << "\n";
            continue;
        }

        try {
            session->send(server, data);
        } catch (const std::exception& e) {
            std::cerr << "Erreur d'envoi au client " << clientID
                      << " : " << e.what() << "\n";
        }
    }

}

void NetworkServer::listen() {
    server.listen(port);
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
