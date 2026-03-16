#include "NetworkServer.hpp"


void NetworkServer::run() {
    server.init_asio();

    server.set_open_handler([](websocketpp::connection_hdl handler) {
        std::cout << "Client connecté\n";
    });

    auto f = [](websocketpp::connection_hdl handler) {
        std::cout << "Client deconnecté\n";
    };

    server.set_close_handler(f);

    server.set_message_handler([this](websocketpp::connection_hdl hdl, Server::message_ptr msg) {
        
        
        std::cout << "Reçu: " << msg->get_payload() << '\n';

        websocketpp::lib::error_code ec;
        server.send(hdl, msg->get_payload(), msg->get_opcode(), ec);

        if (ec) {
            std::cout << "échoué" << ec.message() << '\n';
        }
    });
    

    listen();    


    server.start_accept();

    std::cout << "listening sur port: " << PORT << "\n";

    server.run();

}


void NetworkServer::listen() {
        server.listen(PORT);
};
void NetworkServer::sendToClient() {
    ;
}

void NetworkServer::update() {
    ;
}