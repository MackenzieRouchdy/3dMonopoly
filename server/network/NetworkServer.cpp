#include "NetworkServer.hpp"

#include "MessageBuilder.hpp"
#include "MessageParser.hpp"
#include "Message.hpp"
#include <iostream>
#include <websocketpp/common/asio_ssl.hpp>

// CONFIGURATION TLS (WSS)
websocketpp::lib::shared_ptr<websocketpp::lib::asio::ssl::context> NetworkServer::on_tls_init(websocketpp::connection_hdl hdl) {
    // Création du contexte SSL en forçant TLS v1.2 minimum pour la sécurité
    auto ctx = websocketpp::lib::make_shared<websocketpp::lib::asio::ssl::context>(
        websocketpp::lib::asio::ssl::context::tlsv12
    );

    try {
        // Options de sécurité recommandées
        ctx->set_options(websocketpp::lib::asio::ssl::context::default_workarounds |
                         websocketpp::lib::asio::ssl::context::no_sslv2 |
                         websocketpp::lib::asio::ssl::context::no_sslv3 |
                         websocketpp::lib::asio::ssl::context::single_dh_use);

        // ASSURE-TOI QUE CES FICHIERS SONT DANS LE MÊME DOSSIER QUE TON EXÉCUTABLE
        ctx->use_certificate_chain_file("server.crt");
        ctx->use_private_key_file("server.key", websocketpp::lib::asio::ssl::context::pem);
        
    } catch (std::exception& e) {
        std::cerr << "Erreur critique TLS Init : " << e.what() << "\n";
    }
    return ctx;
}

// HANDLERS WEBSOCKET
void NetworkServer::configureOnClientConnected() {
    server.set_open_handler([this](websocketpp::connection_hdl handler) {
        std::cout << "Client connecté (Sécurisé)\n";

        // Create a new Session
        int clientID = sessionManager.addNewSession(handler);

        // Json data
        json data = MessageBuilder::buildResponse(1, 2, {"clientID", clientID});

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

            // Conversion into the class Message
            Message m = MessageParser::parse(rawdata);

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

    server.set_tls_init_handler([this](websocketpp::connection_hdl hdl) {
        return this->on_tls_init(hdl);
    });

    configureOnClientConnected();
    configureOnClientDisconnected();   
    configureOnMessage(); 

    listen();    
    
    server.start_accept();
    std::cout << "Serveur WSS en écoute sur le port : " << port << " (TLS Activé)\n";

    server.run();
}
