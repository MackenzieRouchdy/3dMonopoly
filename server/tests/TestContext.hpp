#pragma once
#define ASIO_STANDALONE
#include "websocketpp/config/asio.hpp"
#include "websocketpp/client.hpp"
#include "json.hpp"
#include <memory>
#include <thread>
#include <chrono>
#include <vector>

typedef websocketpp::client<websocketpp::config::asio_tls> client;
using json = nlohmann::json;

const int NB_TOURS = 8;

struct TourInfo {
    int numeroTour;
    int joueur;
    int d1, d2;
    bool isDouble;
    int d1_rejoue;
    int d2_rejoue;
    int positionAttendue;
};

static TourInfo tourTableau[NB_TOURS] = {
    {1, 1, 1, 2, false, 0, 0,  3},
    {2, 2, 3, 4, false, 0, 0,  7},
    {3, 1, 4, 4,  true, 1, 2, 11},
    {4, 2, 5, 2, false, 0, 0, 14},
    {5, 1, 2, 3, false, 0, 0, 16},
    {6, 2, 3, 3,  true, 2, 1, 23},
    {7, 1, 6, 4, false, 0, 0, 26},
    {8, 2, 1, 2, false, 0, 0, 26},
};

struct TestContext {
    inline static std::unique_ptr<client> c1 = nullptr;
    inline static std::unique_ptr<client> c2 = nullptr;
    inline static websocketpp::connection_hdl h1, h2;
    inline static int id1 = -1, id2 = -1;

    // Tous les messages reçus
    inline static std::vector<json> messages1, messages2;

    // Raccourcis — dernier message reçu
    inline static json lastResponse1, lastResponse2;
    inline static json lastBroadcast1, lastBroadcast2;

    inline static int currentMatchID = -1;
    inline static int pos1 = 0;
    inline static int pos2 = 0;
    inline static int tourActuel = 0;

    static TourInfo& getTourActuel() { return tourTableau[tourActuel]; }
    static void tourSuivant() { tourActuel++; }

    // Cherche un message par mainID dans la liste
    static json findMessage(std::vector<json>& msgs, int mainID) {
        for (auto it = msgs.rbegin(); it != msgs.rend(); ++it) {
            if ((*it).contains("mainID") && (*it)["mainID"].get<int>() == mainID)
                return *it;
        }
        return json();
    }

    // Cherche un SERVER_PUSH par eventType
    static json findEvent(std::vector<json>& msgs, int eventType) {
        for (auto it = msgs.rbegin(); it != msgs.rend(); ++it) {
            if ((*it).contains("mainID") && (*it)["mainID"].get<int>() == 4 &&
                (*it)["data"].contains("eventType") &&
                (*it)["data"]["eventType"].get<int>() == eventType)
                return *it;
        }
        return json();
    }

    static void init() {
        if (!c1) { c1 = std::make_unique<client>(); setupClient(*c1, h1, id1, lastResponse1, lastBroadcast1, messages1); }
        if (!c2) { c2 = std::make_unique<client>(); setupClient(*c2, h2, id2, lastResponse2, lastBroadcast2, messages2); }
        for(int i = 0; i < 20 && (id1 == -1 || id2 == -1); ++i) {
            c1->poll(); c2->poll();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    static void clearResponses() {
        lastResponse1  = json();
        lastResponse2  = json();
        lastBroadcast1 = json();
        lastBroadcast2 = json();
        messages1.clear();
        messages2.clear();
    }

private:
    static void setupClient(client& c, websocketpp::connection_hdl& h,
                            int& id_out, json& resp_out, json& broadcast_out,
                            std::vector<json>& all_msgs) {
        c.init_asio();
        c.clear_access_channels(websocketpp::log::alevel::all);

        c.set_tls_init_handler([](websocketpp::connection_hdl) {
            auto ctx = std::make_shared<websocketpp::lib::asio::ssl::context>(
                websocketpp::lib::asio::ssl::context::tlsv12);
            ctx->set_verify_mode(websocketpp::lib::asio::ssl::verify_none);
            return ctx;
        });

        c.set_message_handler([&id_out, &resp_out, &broadcast_out, &all_msgs]
            (websocketpp::connection_hdl, client::message_ptr msg) {
            try {
                json data = json::parse(msg->get_payload());
                all_msgs.push_back(data);

                if (data.contains("mainID") && data["mainID"] == 0 &&
                    data.contains("data") && data["data"].contains("clientID")) {
                    id_out = data["data"]["clientID"].get<int>();
                }

                if (data.contains("mainID") && data["mainID"].get<int>() == 4) {
                    broadcast_out = data;
                } else {
                    resp_out = data;
                }
            } catch(...) {}
        });

        websocketpp::lib::error_code ec;
        auto con = c.get_connection("wss://localhost:10000", ec);
        c.connect(con);
        h = con->get_handle();
    }
};
