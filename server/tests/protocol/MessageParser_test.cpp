#include <UnitTest++.h>
#include "ProtocolTestUtils.hpp"
#include "../../protocol/MessageParser.hpp"

// ─── Tests de format (documentation du protocole) ───────────────────

// Vérifie la structure JSON d'une requête LOGIN
TEST(Protocol_Login_Request_Format) {
    json req = {
        {"mainID", 1},
        {"subID", 1},
        {"data", {
            {"username", "mamadou"},
            {"password", "1234"}
        }}
    };
    CHECK(has_int(req, "mainID"));
    CHECK(has_int(req, "subID"));
    CHECK(has_object(req, "data"));
    CHECK(has_string(req["data"], "username"));
    CHECK(has_string(req["data"], "password"));
}

// ─── Tests sur le vrai MessageParser ────────────────────────────────

// parse retourne un Message avec les bons champs
TEST(MessageParser_Parse_ValidJSON_ReturnsMessage) {
    std::string raw = R"({"mainID":1,"subID":1,"clientID":42,"data":{"username":"mamadou","password":"1234"}})";
    Message m = MessageParser::parse(raw);
    CHECK_EQUAL(1, m.mainID);
    CHECK_EQUAL(1, m.subID);
    CHECK_EQUAL(42, m.clientID);
    CHECK(has_string(m.data, "username"));
}

// parse lève parse_error si le JSON est invalide
TEST(MessageParser_Parse_InvalidJSON_Throws) {
    CHECK_THROW(
        MessageParser::parse("ceci n'est pas du json {{{"),
        nlohmann::json::parse_error
    );
}

// parse lève out_of_range si mainID manque
TEST(MessageParser_Parse_MissingMainID_Throws) {
    std::string raw = R"({"subID":1,"clientID":42,"data":{}})";
    CHECK_THROW(
        MessageParser::parse(raw),
        nlohmann::json::out_of_range
    );
}

// parse lève out_of_range si subID manque
TEST(MessageParser_Parse_MissingSubID_Throws) {
    std::string raw = R"({"mainID":1,"clientID":42,"data":{}})";
    CHECK_THROW(
        MessageParser::parse(raw),
        nlohmann::json::out_of_range
    );
}

// parse avec une action de jeu ROLL_DICE (mainID=3, subID=1)
TEST(MessageParser_Parse_RollDice) {
    std::string raw = R"({"mainID":3,"subID":1,"clientID":42,"data":{"MatchID":7}})";
    Message m = MessageParser::parse(raw);
    CHECK_EQUAL(3, m.mainID);
    CHECK_EQUAL(1, m.subID);
    CHECK_EQUAL(42, m.clientID);
    CHECK(has_int(m.data, "MatchID"));
}
