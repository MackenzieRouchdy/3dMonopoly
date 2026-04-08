#pragma once



// mainID
#define AUTHENTIFICATION 1
#define LOBBY 2
#define GAME 3
#define SERVER_PUSH 4



// Code Error

/* General */
#define BAD_JSON 1

#define UNKNOWN_MESSAGE 3

/* Authentication */
#define AUTH_INVALID 5

#define USERNAME_TAKEN 7

/* Lobby */
#define IMPOSSIBLE_TO_JOIN 10

#define UNACLE_CREATE_LOBBY 0

/* Game */
#define UNKNOWN_ERROR 0



// MAINID = 2 sub = 2
#define EVENT_TYPE 2



// SERVER PUSH : eventType
#define LOBBY_PLAYER_JOINED 0
#define LOBBY_PLAYER_LEFT 0
#define GAME_STARTED 0
#define TURN_CHANGED 0
#define DICE_ROLLED 0
#define END_TURN 0
#define TURN_CHANGED 0
#define HOUSE_BOUGHT 0
#define PROPERTY_BOUGHT 0
#define GOT_OUT_OF_JAIL 0
#define CARD_EFFECT_APPLIED 0



// AuthController, mainID = 1, subId :
#define LOGIN 1
#define LOGOUT 2
#define REGISTER 3



// Error function
#define MATCH_NOT_FOUND 1
#define ERROR_TO_CREAT_MATCH 0



// Tile
enum class TILE { PROPERTY, GO_TO_JAIL, CHANCE, COMMUNITY_CHEST, EMPTY };
