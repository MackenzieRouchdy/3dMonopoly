#include <UnitTest++.h>
#include "ProtocolTestUtils.hpp"
#include "../../protocol/MessageBuilder.hpp"

// ─── Tests buildResponse ─────────────────────────────────────────────

// buildResponse construit bien la structure de base
TEST(MessageBuilder_BuildResponse_ValidStructure) {
    MessageBuilder builder;
    json data = {{"clientID", 42}};
    json result = builder.buildResponse(1, 1, false, data);

    CHECK(has_int(result, "mainID"));
    CHECK(has_int(result, "subID"));
    CHECK(has_bool(result, "erreur"));
    CHECK(has_object(result, "data"));
    CHECK_EQUAL(1, result["mainID"].get<int>());
    CHECK_EQUAL(1, result["subID"].get<int>());
    CHECK_EQUAL(false, result["erreur"].get<bool>());
}

// buildResponse LOGIN succès — clientID dans data
TEST(MessageBuilder_BuildResponse_LoginSuccess) {
    MessageBuilder builder;
    json data = {{"clientID", 42}};
    json result = builder.buildResponse(1, 1, false, data);

    CHECK(has_int(result["data"], "clientID"));
    CHECK_EQUAL(42, result["data"]["clientID"].get<int>());
}

// buildResponse avec erreur=true
TEST(MessageBuilder_BuildResponse_WithError) {
    MessageBuilder builder;
    json data = {{"clientID", 0}};
    json result = builder.buildResponse(1, 1, true, data);

    CHECK_EQUAL(true, result["erreur"].get<bool>());
}

// ─── Tests buildError ────────────────────────────────────────────────

// buildError construit bien une réponse d'erreur standard
TEST(MessageBuilder_BuildError_ValidStructure) {
    MessageBuilder builder;
    json result = builder.buildError(1, 1, 401, "AUTH_INVALID");

    CHECK(has_int(result, "mainID"));
    CHECK(has_bool(result, "erreur"));
    CHECK_EQUAL(true, result["erreur"].get<bool>());
    CHECK(has_int(result["data"], "codeErreur"));
    CHECK(has_string(result["data"], "messageErreur"));
    CHECK_EQUAL(401, result["data"]["codeErreur"].get<int>());
    CHECK_EQUAL("AUTH_INVALID",
                result["data"]["messageErreur"].get<std::string>());
}

// buildError USERNAME_TAKEN
TEST(MessageBuilder_BuildError_UsernameTaken) {
    MessageBuilder builder;
    json result = builder.buildError(1, 3, 402, "USERNAME_TAKEN");

    CHECK_EQUAL(true, result["erreur"].get<bool>());
    CHECK_EQUAL("USERNAME_TAKEN",
                result["data"]["messageErreur"].get<std::string>());
}

// ─── Tests buildSnapshot ─────────────────────────────────────────────

// buildSnapshot a toujours mainID=4 et subID=1
TEST(MessageBuilder_BuildSnapshot_CorrectIDs) {
    MessageBuilder builder;
    json state = {{"currentPlayerID", 1}};
    json result = builder.buildSnapshot(4, 1, false, state);

    CHECK_EQUAL(4, result["mainID"].get<int>());
    CHECK_EQUAL(1, result["subID"].get<int>());
    CHECK_EQUAL(false, result["erreur"].get<bool>());
}

// buildSnapshot contient bien un champ state dans data
TEST(MessageBuilder_BuildSnapshot_ContainsState) {
    MessageBuilder builder;
    json state = {{"currentPlayerID", 1}};
    json result = builder.buildSnapshot(4, 1, false, state);

    CHECK(has_object(result, "data"));
    CHECK(has_object(result["data"], "state"));
}

// ─── Tests buildEvent ────────────────────────────────────────────────

// buildEvent a toujours mainID=4 et subID=2
TEST(MessageBuilder_BuildEvent_CorrectIDs) {
    MessageBuilder builder;
    json data = {
        {"eventType", "DICE_ROLLED"},
        {"payload", {{"clientID", 1}, {"dice1", 3}, {"dice2", 5}}}
    };
    json result = builder.buildEvent(4, 2, false, data);

    CHECK_EQUAL(4, result["mainID"].get<int>());
    CHECK_EQUAL(2, result["subID"].get<int>());
    CHECK_EQUAL(false, result["erreur"].get<bool>());
}

// buildEvent DICE_ROLLED contient les bons champs
TEST(MessageBuilder_BuildEvent_DiceRolled) {
    MessageBuilder builder;
    json data = {
        {"eventType", "DICE_ROLLED"},
        {"payload", {{"clientID", 42}, {"dice1", 3}, {"dice2", 5}}}
    };
    json result = builder.buildEvent(4, 2, false, data);

    CHECK(has_string(result["data"], "eventType"));
    CHECK(has_object(result["data"], "payload"));
    CHECK_EQUAL("DICE_ROLLED",
                result["data"]["eventType"].get<std::string>());
    CHECK_EQUAL(3, result["data"]["payload"]["dice1"].get<int>());
    CHECK_EQUAL(5, result["data"]["payload"]["dice2"].get<int>());
}

// buildEvent GAME_ENDED contient winnerID
TEST(MessageBuilder_BuildEvent_GameEnded) {
    MessageBuilder builder;
    json data = {
        {"eventType", "GAME_ENDED"},
        {"payload", {{"winnerID", 3}}}
    };
    json result = builder.buildEvent(4, 2, false, data);

    CHECK_EQUAL("GAME_ENDED",
                result["data"]["eventType"].get<std::string>());
    CHECK_EQUAL(3,
                result["data"]["payload"]["winnerID"].get<int>());
}

// ─── Test existant — format SERVER_PUSH Snapshot ─────────────────────

TEST(Protocol_ServerPush_Snapshot_Format) {
    json push = {
        {"mainID", 4},
        {"subID", 1},
        {"erreur", false},
        {"data", {{"state", json::object()}}}
    };
    CHECK(has_int(push, "mainID"));
    CHECK(has_int(push, "subID"));
    CHECK(has_bool(push, "erreur"));
    CHECK_EQUAL(false, push["erreur"].get<bool>());
    CHECK(has_object(push, "data"));
    CHECK(has_object(push["data"], "state"));
}
