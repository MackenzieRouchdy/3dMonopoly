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
#define LOBBY_PLAYER_JOINED 1
#define LOBBY_PLAYER_LEFT 2
#define GAME_STARTED 3
#define TURN_CHANGED 4
#define DICE_ROLLED 5
#define PROPERTY_BOUGHT 6
#define HOUSE_BUILT 7
#define GOT_OUT_OF_JAIL 8
#define USE_CARD 9
#define END_TURN 10
#define GAME_ENDED 11
#define READY 12


// AuthController, mainID = 1, subId :
#define LOGIN 1
#define LOGOUT 2
#define REGISTER 3



// Error function
#define MATCH_NOT_FOUND 1
#define ERROR_TO_CREAT_MATCH 0
