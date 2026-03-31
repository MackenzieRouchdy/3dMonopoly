#include <UnitTest++.h>
#include "ProtocolTestUtils.hpp"
#include "../../protocol/MessageValidator.hpp"

// ─── Tests de base ───────────────────────────────────────────────────

// Un message LOGIN valide doit passer
TEST(MessageValidator_ValidLogin_ReturnsTrue) {
    Message msg(1, 1, 0, {
        {"username", "mamadou"},
        {"password", "1234"}
    });
    CHECK(MessageValidator::validate(msg));
}

// Un mainID invalide (99) doit échouer
TEST(MessageValidator_InvalidMainID_ReturnsFalse) {
    Message msg(99, 1, 0, json::object());
    CHECK(!MessageValidator::validate(msg));
}

// Un mainID=0 doit échouer
TEST(MessageValidator_ZeroMainID_ReturnsFalse) {
    Message msg(0, 1, 0, json::object());
    CHECK(!MessageValidator::validate(msg));
}

// ─── Tests Auth (mainID=1) ───────────────────────────────────────────

// LOGIN sans password doit échouer
TEST(MessageValidator_Login_MissingPassword_ReturnsFalse) {
    Message msg(1, 1, 0, {{"username", "mamadou"}});
    CHECK(!MessageValidator::validate(msg));
}

// LOGIN sans username doit échouer
TEST(MessageValidator_Login_MissingUsername_ReturnsFalse) {
    Message msg(1, 1, 0, {{"password", "1234"}});
    CHECK(!MessageValidator::validate(msg));
}

// REGISTER valide doit passer
TEST(MessageValidator_Register_Valid_ReturnsTrue) {
    Message msg(1, 3, 0, {
        {"username", "mamadou"},
        {"password", "1234"}
    });
    CHECK(MessageValidator::validate(msg));
}

// LOGOUT (subID=2) sans data doit passer
TEST(MessageValidator_Logout_NoData_ReturnsTrue) {
    Message msg(1, 2, 0, json::object());
    CHECK(MessageValidator::validate(msg));
}

// ─── Tests Lobby (mainID=2) ──────────────────────────────────────────

// CREATE_LOBBY valide doit passer
TEST(MessageValidator_CreateLobby_Valid_ReturnsTrue) {
    Message msg(2, 1, 0, {
        {"lobbyName", "ma partie"},
        {"maxPlayers", 4}
    });
    CHECK(MessageValidator::validate(msg));
}

// CREATE_LOBBY sans lobbyName doit échouer
TEST(MessageValidator_CreateLobby_MissingLobbyName_ReturnsFalse) {
    Message msg(2, 1, 0, {{"maxPlayers", 4}});
    CHECK(!MessageValidator::validate(msg));
}

// JOIN_LOBBY valide doit passer
TEST(MessageValidator_JoinLobby_Valid_ReturnsTrue) {
    Message msg(2, 2, 0, {
        {"MatchID", 7},
        {"username", "mamadou"}
    });
    CHECK(MessageValidator::validate(msg));
}

// JOIN_LOBBY sans MatchID doit échouer
TEST(MessageValidator_JoinLobby_MissingMatchID_ReturnsFalse) {
    Message msg(2, 2, 0, {{"username", "mamadou"}});
    CHECK(!MessageValidator::validate(msg));
}

// ─── Tests Game (mainID=3) ───────────────────────────────────────────

// ROLL_DICE valide doit passer
TEST(MessageValidator_RollDice_Valid_ReturnsTrue) {
    Message msg(3, 1, 0, {{"MatchID", 7}});
    CHECK(MessageValidator::validate(msg));
}

// ROLL_DICE sans MatchID doit échouer
TEST(MessageValidator_RollDice_MissingMatchID_ReturnsFalse) {
    Message msg(3, 1, 0, json::object());
    CHECK(!MessageValidator::validate(msg));
}

// BUY_PROPERTY valide doit passer
TEST(MessageValidator_BuyProperty_Valid_ReturnsTrue) {
    Message msg(3, 2, 0, {
        {"MatchID", 7},
        {"propertyID", 5}
    });
    CHECK(MessageValidator::validate(msg));
}

// BUY_PROPERTY sans propertyID doit échouer
TEST(MessageValidator_BuyProperty_MissingPropertyID_ReturnsFalse) {
    Message msg(3, 2, 0, {{"MatchID", 7}});
    CHECK(!MessageValidator::validate(msg));
}

// ─── Test format réponse erreur ──────────────────────────────────────

TEST(Protocol_Error_Response_Format) {
    json err = {
        {"mainID", 1},
        {"subID", 1},
        {"erreur", true},
        {"data", {
            {"codeErreur", 123},
            {"messageErreur", "AUTH_INVALID"}
        }}
    };
    CHECK(has_int(err, "mainID"));
    CHECK(has_bool(err, "erreur"));
    CHECK_EQUAL(true, err["erreur"].get<bool>());
    CHECK(has_int(err["data"], "codeErreur"));
    CHECK(has_string(err["data"], "messageErreur"));
}
