#include <UnitTest++.h>
#include "ProtocolTestUtils.hpp"
#include "../../protocol/MessageParser.hpp"

// NOTE: UML définit parse(rawData) : Message
// Implémentation actuelle : handleMessage() + assignValues()
// Ces tests suivent l'implémentation réelle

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

// handleMessage parse correctement un JSON valide
TEST(MessageParser_HandleMessage_ValidJSON) {
    MessageParser parser;
    std::string raw = R"({"mainID":1,"subID":1,"data":{"username":"mamadou","password":"1234"}})";
    json result = parser.handleMessage(raw);
    CHECK(result.contains("mainID"));
    CHECK_EQUAL(1, result["mainID"].get<int>());
}

// assignValues remplit correctement mainID, subID et payload
TEST(MessageParser_AssignValues_SetsFields) {
    MessageParser parser;
    std::string raw = R"({"mainID":1,"subID":1,"data":{"username":"mamadou","password":"1234"}})";
    json parsed = parser.handleMessage(raw);
    parser.assignValues(parsed);
    CHECK_EQUAL(1, parser.mainID);
    CHECK_EQUAL(1, parser.subID);
    CHECK(has_string(parser.payload, "username"));
}

// handleMessage lève une exception si le JSON est invalide
TEST(MessageParser_HandleMessage_InvalidJSON_Throws) {
    MessageParser parser;
    CHECK_THROW(
        parser.handleMessage("ceci n'est pas du json {{{"),
        nlohmann::json::parse_error
    );
}

// assignValues lève une exception si un champ obligatoire manque
TEST(MessageParser_AssignValues_MissingSubID_Throws) {
    MessageParser parser;
    json incomplete = {{"mainID", 1}, {"data", {}}};
    CHECK_THROW(
        parser.assignValues(incomplete),
        nlohmann::json::exception
    );
}

// Test avec une action de jeu ROLL_DICE (mainID=3, subID=1)
TEST(MessageParser_AssignValues_RollDice) {
    MessageParser parser;
    std::string raw = R"({"mainID":3,"subID":1,"data":{"clientID":42,"MatchID":7}})";
    json parsed = parser.handleMessage(raw);
    parser.assignValues(parsed);
    CHECK_EQUAL(3, parser.mainID);
    CHECK_EQUAL(1, parser.subID);
    CHECK(has_int(parser.payload, "clientID"));
    CHECK(has_int(parser.payload, "MatchID"));
}
