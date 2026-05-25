#include "ConnexionPlayer3Test.hpp"
#include "Player3Context.hpp"
#include "Code.hpp"
#include <iostream>
#include <thread>
#include <chrono>

static void setupConn3() {
    Player3Context::c = std::make_unique<ws_client>();
    auto& ctx = Player3Context::c;
    ctx->init_asio();
    ctx->clear_access_channels(websocketpp::log::alevel::all);

    ctx->set_tls_init_handler([](websocketpp::connection_hdl) {
        auto tls_ctx = std::make_shared<websocketpp::lib::asio::ssl::context>(websocketpp::lib::asio::ssl::context::tlsv12);
        tls_ctx->set_verify_mode(websocketpp::lib::asio::ssl::verify_none);
        return tls_ctx;
    });

    ctx->set_message_handler([](websocketpp::connection_hdl, ws_client::message_ptr msg) {
        try {
            json data = json::parse(msg->get_payload());
            Player3Context::messages.push_back(data);

            if (data.contains("mainID") && data["mainID"] == 0 &&
                data.contains("data") && data["data"].contains("clientID")) {
                Player3Context::id = data["data"]["clientID"].get<int>();
            }

            if (!data.contains("mainID") || data["mainID"].get<int>() != 4) {
                Player3Context::lastResponse = data;
            }
        } catch(...) {}
    });

    websocketpp::lib::error_code ec;
    auto con = ctx->get_connection("wss://localhost:10000", ec);
    ctx->connect(con);
    Player3Context::h = con->get_handle();
}

void runPlayer3ConnexionSequence() {
    setupConn3();

    for(int i=0; i<20 && Player3Context::id == -1; i++) {
        Player3Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    if (Player3Context::id == -1) {
        printf("[P3 CONNEXION] ERREUR: Impossible de se connecter au serveur.\n");
        return;
    }
    printf("[P3 CONNEXION] Connexion établie. ClientID: %d\n", Player3Context::id);

    json reg = {
        {"mainID", 1}, {"subID", 3}, {"clientID", Player3Context::id},
        {"data", { {"username", "player_test_3"}, {"password", "password123"} }}
    };
    Player3Context::c->send(Player3Context::h, reg.dump(), websocketpp::frame::opcode::text);

    for(int i=0; i<15; i++) {
        Player3Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        if (Player3Context::lastResponse.contains("mainID") && Player3Context::lastResponse["mainID"] == 1) break;
    }
    printf("[P3 CONNEXION] Requête Register traitée.\n");

    json login = {
        {"mainID", 1}, {"subID", 1}, {"clientID", Player3Context::id},
        {"data", { {"username", "player_test_3"}, {"password", "password123"} }}
    };
    Player3Context::c->send(Player3Context::h, login.dump(), websocketpp::frame::opcode::text);

    for(int i=0; i<15; i++) {
        Player3Context::c->poll();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        if (Player3Context::lastResponse.contains("mainID") && Player3Context::lastResponse["mainID"] == 1) break;
    }
    printf("[P3 CONNEXION] Requête Login traitée.\n");
}
