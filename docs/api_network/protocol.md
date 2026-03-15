## 1. Global Message Structure

### 1.1 Request (Client ➔ Server)

Every action initiated by the client must follow this structure:

```json
{
  "mainID": <int>,
  "subID": <int>,
  "data": {
    // Payload ...
  }
}

```

### 1.2 Response (Server ➔ Client)

* **On success (`erreur: false`):** The server will always respond by adding the boolean field `erreur`.

```json
{
  "mainID": <int>,
  "subID": <int>,
  "erreur": <bool>,
  "data": {
    // Payload ...
  }
}

```

* **On failure (`erreur: true`):** The error data format is standardized for all requests.

```json
{
  "mainID": <int>,
  "subID": <int>,
  "erreur": <bool>,
  "data": {
    "codeErreur": <int>,
    "messageErreur": "messageErreur"
  }
}

```

---

### 1.3 Action API (Requests & Responses)

> **Note:** The tables below describe the content of the `"data"` object for client requests and successful server responses. In case of an error, the server will always return the standard error format described in section 1.2.

* ### mainID = 1: Authentication



Management of player login and registration.

| SubID | Action | Sent Payload (Client `data`) | Received Payload (Server `data`) |
| --- | --- | --- | --- |
| **1** | `LOGIN` | `{ "username": <string>, "password": <string> }` | `{ "clientID": <int> }` |
| **2** | `LOGOUT` | `X` | `X` |
| **3** | `REGISTER` | `{ "username": <string>, "password": <string> }` | `{ "clientID": <int> }` |

* ### mainID = 2: Lobby



Management of waiting rooms (lobbies) before starting a game.

| SubID | Action | Sent Payload (Client `data`) | Received Payload (Server `data`) |
| --- | --- | --- | --- |
| **1** | `CREATE_LOBBY` | `{ "clientID": <int>, "lobbyName": <string>, "maxPlayers": <int> }` | `{ "MatchID": <int> }` |
| **2** | `JOIN_LOBBY` | `{ "clientID": <int>, "MatchID": <int>, "username": <string> }` | `{ "players": [ { "clientID": <int>, "username": <string> }, ... ] }` and `Server Push` |
| **3** | `LEAVE_LOBBY` | `{ "clientID": <int>, "MatchID": <int> }` | `Server Push` |
| **4** | `START_GAME` | `{ "clientID": <int>, "MatchID": <int> }` | `{ "numberTurn" : <int>, "mapID": <int>, "moneyStart" : <int>, "currentClientID": <int> }` and `Server Push` |

* ### mainID = 3: Game



Actions a player can perform during their turn.

| SubID | Action | Sent Payload (Client `data`) | Received Payload (Server `data`) |
| --- | --- | --- | --- |
| **1** | `ROLL_DICE` | `{ "clientID": <int>, "MatchID": <int> }` | `Server Push` |
| **2** | `BUY_PROPERTY` | `{ "clientID": <int>, "MatchID": <int>, "propertyID": <int> }` | `Server Push` |
| **3** | `END_TURN` | `{ "clientID": <int>, "MatchID": <int> }` | `Server Push` |

---

## 2. Server Push / Events (MainID = 4)

`SERVER_PUSH` messages are sent by the server on its own initiative (without a prior client request), usually to update the game state or notify players of an action.

* ### subID = 1: SNAPSHOT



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

* ### subID = 2: EVENT



A short broadcast message describing a specific state change in real-time.

```json
{
  "mainID": 4,
  "subID": 2,
  "erreur": false,
  "data": {
    "eventType": "<eventType>",
    "payload": {
      // New game event
    }
  }
}

```

* **List of `eventType` (subID = 2)**

| Category | Event Type (`eventType`) | Trigger / Context | Expected JSON Payload (`payload`) |
| --- | --- | --- | --- |
| **Lobby (MainID = 2)** |  |  |  |
|  | `LOBBY_PLAYER_JOINED` | A player joined the lobby. | `{ "clientID": <int>, "username": <string> }` |
|  | `LOBBY_PLAYER_LEFT` | Following the `LEAVE_LOBBY` client action. | `{ "clientID": <int> }` |
|  | `GAME_STARTED` | Following the `START_GAME` client action by the host. | `{ "nombre_tour" : <int>, "mapID": <int>, "moneyStart" : <int>, "currentClientID": <int> }` |
| **Game Turn (MainID = 3)** |  |  |  |
|  | `TURN_CHANGED` | Following the `END_TURN` action or at game start. Indicates whose turn it is. | `{ "currentClientID": <int> }` |
| **Movement & Dice** |  |  |  |
|  | `DICE_ROLLED` | Following the `ROLL_DICE` client action. | `{ "clientID": <int>, "dice1": <int>, "dice2": <int>, ("card" : <int>) }` |
| **Properties & Purchase** |  |  |  |
|  | `PROPERTY_BOUGHT` | Following the `BUY_PROPERTY` client action. | `{ "clientID": <int>, "propertyID": <int> }` |
|  | `HOUSE_BUILT` | A player built a house. | `{ "clientID": <int>, "propertyID": <int>, "totalHouses": <int> }` |
|  | `HOTEL_BUILT` | A player built a hotel. | `{ "clientID": <int>, "propertyID": <int> }` |
| **Cards & Jail** |  |  |  |
|  | `GOT_OUT_OF_JAIL` | The player paid $50 or used a card. | `{ "clientID": <int> }` |
| **End of Game & Victory** |  |  |  |
|  | `PLAYER_BANKRUPT` | A player has no more money to pay rent/taxes. Their properties are freed. | `{ "clientID": <int> }` |
|  | `GAME_ENDED` | Only one player remains in the game. | `{ "winnerID": <int> }` |

**Deterministic Synchronization Mechanism**

The protocol is based on a deterministic model where the server calculates the game state but only broadcasts the initial random events (such as the dice result or the drawn card ID). Upon receiving a `Server Push`, each client locally simulates all the consequences (moving the token, paying rent, going to jail, etc.) by strictly applying the game rules. This approach significantly reduces the amount of packets sent over the network and avoids concurrency issues. Thus, the server and the clients autonomously reach the exact same final state in perfect synchronization.

---

## 3. Appendix: Error Codes Dictionary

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
