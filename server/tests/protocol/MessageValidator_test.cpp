#include <UnitTest++.h>
#include "ProtocolTestUtils.hpp"
#include "../../protocol/MessageValidator.hpp"


// Un message valide doit passer la validation
TEST(MessageValidator_ValidLogin_ReturnsTrue) {
    MessageValidator validator;
    json msg = {
        {"mainID", 1},
        {"subID", 1},
        {"data", {
            {"username", "mamadou"},
            {"password", "1234"}
        }}
    };
    CHECK(validator.validate(msg));
}

// Un message sans mainID doit échouer
TEST(MessageValidator_MissingMainID_ReturnsFalse) {
    MessageValidator validator;
    json msg = {
        {"subID", 1},
        {"data", {{"username", "mamadou"}}}
    };
    CHECK(!validator.validate(msg));
}

// Un message sans subID doit échouer
TEST(MessageValidator_MissingSubID_ReturnsFalse) {
    MessageValidator validator;
    json msg = {
        {"mainID", 1},
        {"data", {{"username", "mamadou"}}}
    };
    CHECK(!validator.validate(msg));
}

// Un message sans data doit échouer
TEST(MessageValidator_MissingData_ReturnsFalse) {
    MessageValidator validator;
    json msg = {{"mainID", 1}, {"subID", 1}};
    CHECK(!validator.validate(msg));
}

// Un mainID invalide (99) doit échouer
TEST(MessageValidator_InvalidMainID_ReturnsFalse) {
    MessageValidator validator;
    json msg = {
        {"mainID", 99},
        {"subID", 1},
        {"data", {}}
    };
    CHECK(!validator.validate(msg));
}

// ─── Tests Auth (mainID=1) ───────────────────────────────────────────

// LOGIN sans password doit échouer
TEST(MessageValidator_Login_MissingPassword_ReturnsFalse) {
    MessageValidator validator;
    json msg = {
        {"mainID", 1},
        {"subID", 1},
        {"data", {{"username", "mamadou"}}}
        // password manquant
    };
    CHECK(!validator.validate(msg));
}

// REGISTER valide doit passer
TEST(MessageValidator_Register_Valid_ReturnsTrue) {
    MessageValidator validator;
    json msg = {
        {"mainID", 1},
        {"subID", 3},
        {"data", {
            {"username", "mamadou"},
            {"password", "1234"}
        }}
    };
    CHECK(validator.validate(msg));
}

// ─── Tests Lobby (mainID=2) ──────────────────────────────────────────

// CREATE_LOBBY valide doit passer
TEST(MessageValidator_CreateLobby_Valid_ReturnsTrue) {
    MessageValidator validator;
    json msg = {
        {"mainID", 2},
        {"subID", 1},
        {"data", {
            {"clientID", 42},
            {"lobbyName", "ma partie"},
            {"maxPlayers", 4}
        }}
    };
    CHECK(validator.validate(msg));
}

// JOIN_LOBBY sans MatchID doit échouer
TEST(MessageValidator_JoinLobby_MissingMatchID_ReturnsFalse) {
    MessageValidator validator;
    json msg = {
        {"mainID", 2},
        {"subID", 2},
        {"data", {
            {"clientID", 42},
            {"username", "mamadou"}
            // MatchID manquant
        }}
    };
    CHECK(!validator.validate(msg));
}

// ─── Tests Game (mainID=3) ───────────────────────────────────────────

// ROLL_DICE valide doit passer
TEST(MessageValidator_RollDice_Valid_ReturnsTrue) {
    MessageValidator validator;
    json msg = {
        {"mainID", 3},
        {"subID", 1},
        {"data", {
            {"clientID", 42},
            {"MatchID", 7}
        }}
    };
    CHECK(validator.validate(msg));
}

// BUY_PROPERTY sans propertyID doit échouer
TEST(MessageValidator_BuyProperty_MissingPropertyID_ReturnsFalse) {
    MessageValidator validator;
    json msg = {
        {"mainID", 3},
        {"subID", 2},
        {"data", {
            {"clientID", 42},
            {"MatchID", 7}
            // propertyID manquant
        }}
    };
    CHECK(!validator.validate(msg));
}

// ─── Test format réponse erreur (existant, on le garde) ──────────────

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
