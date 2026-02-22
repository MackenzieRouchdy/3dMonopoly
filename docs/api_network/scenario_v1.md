# Scénario de test V1 — Protocole JSON (Monopoly Multijoueur)

Objectif : permettre aux équipes **Godot** et **Serveur C++** de tester rapidement le protocole (requêtes/réponses + server push).
Ce scénario couvre : **LOGIN → CREATE_LOBBY → JOIN_LOBBY → START_GAME → SNAPSHOT/EVENT**.

> Convention :
> - `clientID = 0` avant login.
> - Les réponses sont au format `{ mainID, subID, erreur, data }`.
> - Les messages `SERVER_PUSH` (mainID=4) sont envoyés spontanément par le serveur.

---

## A) Client 1 se connecte et crée un lobby

### 1) Client1 → Serveur : LOGIN (mainID=1, subID=1)
```json
{
  "mainID": 1,
  "subID": 1,
  "clientID": 0,
  "data": { "username": "mamadou", "password": "1234" }
}
```

### 2) Serveur → Client1 : LOGIN OK
```json
{
  "mainID": 1,
  "subID": 1,
  "erreur": false,
  "data": { "clientID": 17 }
}
```

### 3) Client1 → Serveur : CREATE_LOBBY (mainID=2, subID=1)
```json
{
  "mainID": 2,
  "subID": 1,
  "clientID": 17,
  "data": { "lobbyName": "Lobby_Test", "mapID": 1, "maxPlayers": 4 }
}
```

### 4) Serveur → Client1 : CREATE_LOBBY OK
```json
{
  "mainID": 2,
  "subID": 1,
  "erreur": false,
  "data": { "lobbyID": 99 }
}
```

---

## B) Client 2 se connecte et rejoint le lobby

### 5) Client2 → Serveur : LOGIN
```json
{
  "mainID": 1,
  "subID": 1,
  "clientID": 0,
  "data": { "username": "leo", "password": "abcd" }
}
```

### 6) Serveur → Client2 : LOGIN OK
```json
{
  "mainID": 1,
  "subID": 1,
  "erreur": false,
  "data": { "clientID": 18 }
}
```

### 7) Client2 → Serveur : JOIN_LOBBY (mainID=2, subID=2)
> Remarque : selon votre choix final, le champ `username` dans JOIN_LOBBY peut être optionnel.  
> Ici on le met pour coller au protocole que vous avez partagé.
```json
{
  "mainID": 2,
  "subID": 2,
  "clientID": 18,
  "data": { "lobbyID": 99, "username": "leo" }
}
```

### 8) Serveur → Client2 : JOIN_LOBBY OK (liste des joueurs)
```json
{
  "mainID": 2,
  "subID": 2,
  "erreur": false,
  "data": {
    "players": [
      { "clientID": 17, "username": "mamadou" },
      { "clientID": 18, "username": "leo" }
    ]
  }
}
```

### 9) Serveur → (Client1 & Client2) : SERVER_PUSH EVENT — PLAYER_JOINED
```json
{
  "mainID": 4,
  "subID": 2,
  "erreur": false,
  "data": {
    "lobbyID": 99,
    "eventType": "PLAYER_JOINED",
    "payload": { "clientID": 18, "username": "leo" }
  }
}
```

---

## C) Démarrer la partie + synchronisation initiale

### 10) Client1 (owner) → Serveur : START_GAME (mainID=2, subID=4)
```json
{
  "mainID": 2,
  "subID": 4,
  "clientID": 17,
  "data": {}
}
```

### 11) Serveur → Client1 : START_GAME OK
```json
{
  "mainID": 2,
  "subID": 4,
  "erreur": false,
  "data": {}
}
```

### 12) Serveur → (Client1 & Client2) : SERVER_PUSH EVENT — GAME_STARTED
```json
{
  "mainID": 4,
  "subID": 2,
  "erreur": false,
  "data": {
    "lobbyID": 99,
    "eventType": "GAME_STARTED",
    "payload": {}
  }
}
```

### 13) Serveur → (Client1 & Client2) : SERVER_PUSH SNAPSHOT — état complet initial
> `state` est volontairement minimal ici. Il pourra évoluer avec la logique du jeu.
```json
{
  "mainID": 4,
  "subID": 1,
  "erreur": false,
  "data": {
    "lobbyID": 99,
    "state": {
      "currentClientID": 17,
      "players": [
        { "clientID": 17, "username": "mamadou", "money": 1500, "position": 0 },
        { "clientID": 18, "username": "leo", "money": 1500, "position": 0 }
      ]
    }
  }
}
```

---

## D) Exemple d'action de jeu : lancer les dés (serveur autoritaire)

### 14) Client1 → Serveur : ROLL_DICE (mainID=3, subID=1)
```json
{
  "mainID": 3,
  "subID": 1,
  "clientID": 17,
  "data": {}
}
```

### 15) Serveur → Client1 : ROLL_DICE OK (ACK)
```json
{
  "mainID": 3,
  "subID": 1,
  "erreur": false,
  "data": {}
}
```

### 16) Serveur → (Client1 & Client2) : SERVER_PUSH EVENT — DICE_ROLLED
> Le **serveur** génère les dés et broadcast le résultat.
```json
{
  "mainID": 4,
  "subID": 2,
  "erreur": false,
  "data": {
    "lobbyID": 99,
    "eventType": "DICE_ROLLED",
    "payload": { "clientID": 17, "dice1": 3, "dice2": 5 }
  }
}
```

### 17) Serveur → (Client1 & Client2) : SERVER_PUSH EVENT — PLAYER_MOVED (exemple)
```json
{
  "mainID": 4,
  "subID": 2,
  "erreur": false,
  "data": {
    "lobbyID": 99,
    "eventType": "PLAYER_MOVED",
    "payload": { "clientID": 17, "newPosition": 8 }
  }
}
```

---

## E) Scénario d’erreur (exemple)

### 18) Client2 → Serveur : ROLL_DICE alors que ce n'est pas son tour
```json
{
  "mainID": 3,
  "subID": 1,
  "clientID": 18,
  "data": {}
}
```

### 19) Serveur → Client2 : ERREUR NOT_YOUR_TURN
```json
{
  "mainID": 3,
  "subID": 1,
  "erreur": true,
  "data": {
    "codeErreur": "NOT_YOUR_TURN",
    "messageErreur": "Ce n'est pas ton tour"
  }
}
```

---

## Notes de test (checklist)

- [ ] Le serveur répond toujours avec `{ mainID, subID, erreur, data }`.
- [ ] `SERVER_PUSH` utilise toujours `mainID=4` et `subID=1 (SNAPSHOT)` ou `subID=2 (EVENT)`.
- [ ] Quand un joueur rejoint, tout le lobby reçoit `PLAYER_JOINED`.
- [ ] Quand la partie démarre, tout le lobby reçoit `GAME_STARTED` puis un `SNAPSHOT`.
- [ ] Les dés sont générés côté serveur et broadcast via `DICE_ROLLED`.
