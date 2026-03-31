#include <UnitTest++.h>
#include "ProtocolTestUtils.hpp"
#include "../../protocol/MessageBuilder.hpp"

// ─── Tests buildResponse ─────────────────────────────────────────────

// buildResponse construit bien la structure de base
TEST(MessageBuilder_BuildResponse_ValidStructure) {
    json data = {{"clientID", 42}};
    json result = MessageBuilder::buildResponse(1, 1, data);

    CHECK(has_int(result, "mainID"));
    CHECK(has_int(result, "subID"));
    CHECK(has_bool(result, "erreur"));
    CHECK_EQUAL(1, result["mainID"].get<int>());
    CHECK_EQUAL(1, result["subID"].get<int>());
    CHECK_EQUAL(false, result["erreur"].get<bool>());
}

// buildResponse LOGIN succès — data présent dans la réponse
TEST(MessageBuilder_BuildResponse_LoginSuccess) {
    json data = {{"clientID", 42}};
    json result = MessageBuilder::buildResponse(1, 1, data);

    CHECK(result.contains("data"));
}

// buildResponse retourne toujours erreur=false
TEST(MessageBuilder_BuildResponse_ErrorAlwaysFalse) {
    json data = json::object();
    json result = MessageBuilder::buildResponse(2, 1, data);

    CHECK_EQUAL(false, result["erreur"].get<bool>());
}

// buildResponse mainID et subID sont corrects
TEST(MessageBuilder_BuildResponse_CorrectIDs) {
    json data = json::object();
    json result = MessageBuilder::buildResponse(3, 1, data);

    CHECK_EQUAL(3, result["mainID"].get<int>());
    CHECK_EQUAL(1, result["subID"].get<int>());
}

// ─── Tests buildError ────────────────────────────────────────────────

// buildError construit bien la structure de base
TEST(MessageBuilder_BuildError_ValidStructure) {
    json result = MessageBuilder::buildError(1, 1, 401, "AUTH_INVALID");

    CHECK(has_int(result, "mainID"));
    CHECK(has_int(result, "subID"));
    CHECK(has_bool(result, "erreur"));
    CHECK_EQUAL(true, result["erreur"].get<bool>());
}

// buildError contient les bons champs dans data
TEST(MessageBuilder_BuildError_ContainsErrorFields) {
    json result = MessageBuilder::buildError(1, 1, 401, "AUTH_INVALID");

    CHECK(has_int(result["data"], "codeErreur"));
    CHECK(has_string(result["data"], "messageErreur"));
    CHECK_EQUAL(401, result["data"]["codeErreur"].get<int>());
    CHECK_EQUAL("AUTH_INVALID",
                result["data"]["messageErreur"].get<std::string>());
}

// buildError USERNAME_TAKEN
TEST(MessageBuilder_BuildError_UsernameTaken) {
    json result = MessageBuilder::buildError(1, 3, 402, "USERNAME_TAKEN");

    CHECK_EQUAL(true, result["erreur"].get<bool>());
    CHECK_EQUAL("USERNAME_TAKEN",
                result["data"]["messageErreur"].get<std::string>());
}

// buildError retourne toujours erreur=true
TEST(MessageBuilder_BuildError_ErrorAlwaysTrue) {
    json result = MessageBuilder::buildError(3, 1, 500, "SERVER_ERROR");

    CHECK_EQUAL(true, result["erreur"].get<bool>());
}

// buildError mainID et subID sont corrects
TEST(MessageBuilder_BuildError_CorrectIDs) {
    json result = MessageBuilder::buildError(2, 2, 404, "NOT_FOUND");

    CHECK_EQUAL(2, result["mainID"].get<int>());
    CHECK_EQUAL(2, result["subID"].get<int>());
}

// ─── Test format SERVER_PUSH Snapshot ────────────────────────────────

// Vérifie le format attendu d'un SERVER_PUSH snapshot (mainID=4)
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
