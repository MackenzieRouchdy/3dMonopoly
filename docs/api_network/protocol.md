# Server & Client Communication Protocol

## Network Philosophy

The game uses a **deterministic model**. This means the client does not ask the server "Where is my token?". The server only announces key actions (e.g., "Player 1 rolled a 6"). **It is up to the client to calculate the animation, movement, and consequences (paying rent, etc.) using its own scripts.**

-----

## 1\. Global Structure

All exchanged messages are in JSON format and use a standardized "envelope".

### 📤 Client Request (Sent by Client)

The client must always provide a `mainID` (category), a `subID` (specific action), and a `data` object containing parameters.

```json
{
  "mainID": <int>,
  "subID": <int>,
  "data": {
    // ...
  }
}
````

### 📥 Server Response (Direct Response)

When the client makes a request, the server **always** responds with the same envelope, but adds an `erreur` (boolean) field.

**✅ On Success (`erreur: false`) :**

```json
{
  "mainID": <int>,
  "subID": <int>,
  "erreur": false,
  "data": {
    // ..
  }
}
```

**❌ On Error (`erreur: true`) :**

```json
{
  "mainID": <int>,
  "subID": <int>,
  "erreur": true,
  "data": {
    "codeErreur": <int>,
    "messageErreur": "<string>"
  }
}
```

-----

## 2\. Client Actions (Requests & Responses)

> ⚠️ **Note:** The responses illustrated below assume the action was successful (`"erreur": false`). In case of failure, the server will always return `"erreur": true` along with the standard error format (see Section 1).

### 🟢 MAIN ID 1 : Authentication

| Action | SubID | Sent by Client (Full Request) | Server Response (Full Response) |
| :--- | :---: | :--- | :--- |
| **Login** | `1` | <pre><code>{<br>  "mainID": 1,<br>  "subID": 1,<br>  "data": {<br>    "username": "string",<br>    "password": "string"<br>  }<br>}</code></pre> | <pre><code>{<br>  "mainID": 1,<br>  "subID": 1,<br>  "erreur": false,<br>  "data": {<br>    "clientID": int<br>  }<br>}</code></pre> |
| **Logout** | `2` | <pre><code>{<br>  "mainID": 1,<br>  "subID": 2,<br>  "data": {}<br>}</code></pre> | <pre><code>{<br>  "mainID": 1,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {}<br>}</code></pre> |
| **Register** | `3` | <pre><code>{<br>  "mainID": 1,<br>  "subID": 3,<br>  "data": {<br>    "username": "string",<br>    "password": "string"<br>  }<br>}</code></pre> | <pre><code>{<br>  "mainID": 1,<br>  "subID": 3,<br>  "erreur": false,<br>  "data": {<br>    "clientID": int<br>  }<br>}</code></pre> |

-----

### 🔵 MAIN ID 2 : Lobby (Waiting Rooms)

> 🟨 **BROADCAST EXPLANATION ( YELLOW BOXES ) :** If a server response is enclosed in a **yellow box**, it means this response is a **Broadcast**. The server does not just reply to the player who sent the request, but sends this exact JSON payload to **all players** currently in the lobby or game.

| Action | SubID | Sent by Client (Full Request) | Server Response to asker | Server Response to other players |
| :--- | :---: | :--- | :--- | :--- |
| **Create Lobby** | `1` | <pre><code>{<br>  "mainID": 2,<br>  "subID": 1,<br>  "data": {<br>    "clientID": int,<br>    "mapID": int,<br>    "numberTurn": int, // -1 for infinite turns <br>    "moneyStart": int<br>  }<br>}</code></pre> | <pre><code>{<br>  "mainID": 2,<br>  "subID": 1,<br>  "erreur": false,<br>  "data": {<br>    "matchID": int<br>  }<br>}</code></pre> | <pre><code>X</code></pre> |
| **Leave Lobby** | `3` | <pre><code>{<br>  "mainID": 2,<br>  "subID": 3,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int<br>  }<br>}</code></pre> | <pre><code>X</code></pre> | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "LOBBY\_PLAYER\_LEFT",<br>    "payload": {<br>      "clientID": int<br>    }<br>  }<br>}</code></pre> |
| **Join Lobby** | `2` | <pre><code>{<br>  "mainID": 2,<br>  "subID": 2,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int,<br>    "username": "string"<br>  }<br>}</code></pre> | <pre><code>{<br>  "mainID": 2,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "mapID": int,<br>    "numberTurn": int, // -1, pour tour infini<br>    "moneyStart": int,  <br>    "players": [<br>      { "clientID": int, "username": "string" }<br>    ]<br>  }<br>}</code></pre> | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "LOBBY\_PLAYER\_JOINED",<br>    "payload": {<br>      "clientID": int,<br>      "username": "string"<br>    }<br>  }<br>}</code></pre> |
| **Start Game** | `4` | <pre><code>{<br>  "mainID": 2,<br>  "subID": 4,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "GAME\_STARTED",<br>    "payload": {}<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "GAME\_STARTED",<br>    "payload": {}<br>  }<br>}</code></pre> |
| **Ready** | `5` | <pre><code>{<br>  "mainID": 2,<br>  "subID": 5,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "TURN\_CHANGED",<br>    "payload": {<br>      "currentClientID": int<br>    }<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "TURN\_CHANGED",<br>    "payload": {<br>      "currentClientID": int<br>    }<br>  }<br>}</code></pre> |

-----

### 🔴 MAIN ID 3 : In-Game Actions

> 🟨 **BROADCAST EXPLANATION ( YELLOW BOXES ) :** If a server response is enclosed in a **yellow box**, it means this response is a **Broadcast**. The server does not just reply to the player who sent the request, but sends this exact JSON payload to **all players** currently in the lobby or game.

| Action | SubID | Sent by Client (Full Request) | Server Response (Full Response) |
| :--- | :---: | :--- | :--- |
| **Roll Dice** | `1` | <pre><code>{<br>  "mainID": 3,<br>  "subID": 1,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "DICE\_ROLLED",<br>    "payload": {<br>      "clientID": int,<br>      "dice1": int,<br>      "dice2": int,<br>      "card": int<br>    }<br>  }<br>}</code></pre> |
| **Get out of jail**<br> **(Pay fee to exit)** | `2` | <pre><code>{<br>  "mainID": 3,<br>  "subID": 2,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "GOT\_OUT\_OF\_JAIL",<br>    "payload": {<br>      "clientID": int<br>    }<br>  }<br>}</code></pre> |
| **Use a Card**<br> **(Player uses a card**<br>**from their inventory)** | `3` | <pre><code>{<br>  "mainID": 3,<br>  "subID": 3,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int,<br>    "cardID": int<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "USE\_CARD",<br>    "payload": {<br>      "clientID": int<br>    }<br>  }<br>}</code></pre> |
| **Buy Property** | `4` | <pre><code>{<br>  "mainID": 3,<br>  "subID": 4,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int,<br>    "propertyID": int<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "PROPERTY\_BOUGHT",<br>    "payload": {<br>      "clientID": int,<br>      "propertyID": int<br>    }<br>  }<br>}</code></pre> |
| **Build a House** | `5` | <pre><code>{<br>  "mainID": 3,<br>  "subID": 5,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int,<br>    "propertyID": int<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "HOUSE\_BUILT",<br>    "payload": {<br>      "clientID": int,<br>      "propertyID": int,<br>      "totalHouses": int<br>    }<br>  }<br>}</code></pre>|
| **End Turn** | `6` | <pre><code>{<br>  "mainID": 3,<br>  "subID": 6,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "END\_TURN",<br>    "payload": {<br>      "clientID": int<br>    }<br>  }<br>}</code></pre> |
| **Ready for next turn** | `7` | <pre><code>{<br>  "mainID": 3,<br>  "subID": 7,<br>  "data": {<br>    "clientID": int,<br>    "matchID": int<br>  }<br>}</code></pre> | <pre style="border: 2px solid rgba(255, 252, 53, 0.72);"><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "TURN\_CHANGED",<br>    "payload": {<br>      "currentClientID": int<br>    }<br>  }<br>}</code></pre> |

-----

## 3\. Events (Server Push) - MAIN ID 4

### ⚡ SubID 1 : SNAPSHOT (Reconnection)

A "full picture" of the game state (used when starting the game, reconnecting, or for a global resync).

```json
{
  "mainID": 4,
  "subID": 1,
  "erreur": false,
  "data": {
    "state": { 
      // Full game state
    }
  }
}
```

### ⚡ SubID 2 : List of `eventType`

| Category | Event Type (`eventType`) | Trigger / Context | Expected JSON Payload (`payload`) |
| :--- | :--- | :--- | :--- |
| **Lobby (MainID = 2)** | `LOBBY_PLAYER_JOINED` | A player joined the lobby. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "LOBBY\_PLAYER\_JOINED",<br>    "payload": {<br>      "clientID": int,<br>      "username": "string"<br>    }<br>  }<br>}</code></pre> |
| | `LOBBY_PLAYER_LEFT` | Following the `LEAVE_LOBBY` client action. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "LOBBY\_PLAYER\_LEFT",<br>    "payload": {<br>      "clientID": int<br>    }<br>  }<br>}</code></pre> |
| | `GAME_STARTED` | Following the `START_GAME` client action by the host. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "GAME\_STARTED",<br>    "payload": {<br>      "nombre\_tour": int,<br>      "mapID": int,<br>      "moneyStart": int,<br>      "currentClientID": int<br>    }<br>  }<br>}</code></pre> |
| **Game Turn (MainID = 3)** | `TURN_CHANGED` | Following the `END_TURN` action or at game start. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "TURN\_CHANGED",<br>    "payload": {<br>      "currentClientID": int<br>    }<br>  }<br>}</code></pre> |
| | `DICE_ROLLED` | Following the `ROLL_DICE` client action. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "DICE\_ROLLED",<br>    "payload": {<br>      "clientID": int,<br>      "dice1": int,<br>      "dice2": int,<br>      "card": int<br>    }<br>  }<br>}</code></pre> |
| | `PROPERTY_BOUGHT` | Following the `BUY_PROPERTY` client action. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "PROPERTY\_BOUGHT",<br>    "payload": {<br>      "clientID": int,<br>      "propertyID": int<br>    }<br>  }<br>}</code></pre> |
| | `HOUSE_BUILT` | A player built a house. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "HOUSE\_BUILT",<br>    "payload": {<br>      "clientID": int,<br>      "propertyID": int,<br>      "totalHouses": int<br>    }<br>  }<br>}</code></pre> |
| | `GOT_OUT_OF_JAIL` | The player paid $50, used a card, or rolled a double. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "GOT\_OUT\_OF\_JAIL",<br>    "payload": {<br>      "clientID": int<br>    }<br>  }<br>}</code></pre> |
| | `USE_CARD` | The player uses a card from their inventory. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "USE\_CARD",<br>    "payload": {<br>      "clientID": int<br>    }<br>  }<br>}</code></pre> |
| | `END_TURN` | The end of a player's turn. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "END\_TURN",<br>    "payload": {<br>      "clientID": int<br>    }<br>  }<br>}</code></pre> |
| **End of Game & Victory** | `GAME_ENDED` | If the number of turns is reached or a player has no more money. | <pre><code>{<br>  "mainID": 4,<br>  "subID": 2,<br>  "erreur": false,<br>  "data": {<br>    "eventType": "GAME\_ENDED",<br>    "payload": {<br>      "winnerID": int<br>    }<br>  }<br>}</code></pre> |

-----

## 4\. Error Codes (Dictionary)

Codes that can be returned in the `"codeErreur"` field if a request fails (`erreur: true`).

| Category | Error Code | Explanation |
| --- | --- | --- |
| **General** | `BAD_JSON` | The sent JSON format is invalid or corrupted. |
|  | `VALIDATION_ERROR` | The sent data is incomplete or has the wrong type. |
|  | `UNKNOWN_MESSAGE` | The MainID or SubID is not recognized by the server. |
|  | `INTERNAL_ERROR` | Unexpected critical error on the server side. |
| **Authentication** | `AUTH_INVALID` | Incorrect username or password. |
|  | `AUTH_REQUIRED` | Action denied: user is not logged in. |
|  | `USERNAME_TAKEN` | Registration denied: username already exists. |
| **Lobby** | `LOBBY_NOT_FOUND` | The requested lobby does not exist (or no longer exists). |
|  | `LOBBY_FULL` | Cannot join: the lobby has reached its player limit. |
|  | `ALREADY_IN_LOBBY` | The player is already in a lobby. |
|  | `NOT_LOBBY_OWNER` | Action denied: only the lobby creator has this right. |
|  | `NOT_ENOUGH_PLAYERS` | Cannot start: not enough players in the lobby. |
| **Game** | `NOT_IN_GAME` | The player is not associated with any active game. |
|  | `NOT_YOUR_TURN` | Action denied: it is not this player's turn. |
|  | `INVALID_ACTION` | The requested action is not allowed in this context. |
|  | `INSUFFICIENT_FUNDS` | The player does not have enough money for this transaction. |
|  | `PROPERTY_NOT_FOR_SALE` | This property is already owned or cannot be bought. |
|  | `HOUSE_NOT_FOR_SALE` | Cannot buy another house. |
|  | `HOTEL_NOT_FOR_SALE` | Cannot buy a hotel. |
