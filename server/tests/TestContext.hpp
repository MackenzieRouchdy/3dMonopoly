#pragma once
#define ASIO_STANDALONE
#include "websocketpp/config/asio.hpp"
#include "websocketpp/client.hpp"
#include "json.hpp"
#include "DatabaseManager.hpp"
#include <memory>
#include <thread>

typedef websocketpp::client<websocketpp::config::asio_tls> client;
using json = nlohmann::json;

struct TestContext {
    // Utilisation de pointeurs pour éviter l'erreur "no matching function for call to client()"
    inline static std::unique_ptr<client> c1 = nullptr;
    inline static std::unique_ptr<client> c2 = nullptr;
    inline static websocketpp::connection_hdl h1, h2;
    inline static int id1 = -1, id2 = -1;
    inline static json lastResponse1, lastResponse2;
    inline static int currentMatchID = -1;

    static void init() {
        // Initialisation des clients s'ils n'existent pas
        if (!c1) {
            c1 = std::make_unique<client>();
            setupClient(*c1, h1, id1, lastResponse1);
        }
        if (!c2) {
            c2 = std::make_unique<client>();
            setupClient(*c2, h2, id2, lastResponse2);
        }

        // Attente de la connexion et de la réception des clientID (MainID 0)
        for(int i = 0; i < 20 && (id1 == -1 || id2 == -1); ++i) {
            c1->poll(); c2->poll();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    static void clearResponses() {
        lastResponse1 = json();
        lastResponse2 = json();
    }

private:
    static void setupClient(client& c, websocketpp::connection_hdl& h, int& id_out, json& resp_out) {
        c.init_asio();
        c.clear_access_channels(websocketpp::log::alevel::all);
        c.set_tls_init_handler([](websocketpp::connection_hdl) {
            auto ctx = std::make_shared<websocketpp::lib::asio::ssl::context>(websocketpp::lib::asio::ssl::context::tlsv12);
            ctx->set_verify_mode(websocketpp::lib::asio::ssl::verify_none);
            return ctx;
        });

        c.set_message_handler([&id_out, &resp_out](websocketpp::connection_hdl, client::message_ptr msg) {
            try {
                resp_out = json::parse(msg->get_payload());
                if (resp_out["mainID"] == 0) id_out = resp_out["data"]["clientID"];
            } catch(...) {}
        });

        websocketpp::lib::error_code ec;
        auto con = c.get_connection("wss://localhost:10000", ec);
        c.connect(con);
        h = con->get_handle();
    }
};
