# Protocole JSON

## 1. Structure globale des messages

### 1.1 Requête (Client ➔ Serveur)

Chaque action initiée par le client doit respecter la structure suivante :

```json
{
  "mainID": 0,
  "subID": 0,
  "clientID": 0,
  "data": {}
}
```

### 1.2 Réponse (Serveur ➔ Client)

- **En cas de succès (`erreur: false`) :** Le serveur répondra toujours avec l'ajout du champ booléen `erreur`.

```json
{
  "mainID": 0,
  "subID": 0,
  "erreur": false,
  "data": {
    // Payload spécifique à l'action
  }
}
```

- **En cas d'échec (`erreur: true`) :** Le format de la donnée d'erreur est standardisé pour toutes les requêtes.

```json
{
  "mainID": 0,
  "subID": 0,
  "erreur": true,
  "data": {
    "codeErreur": "CODE_SPECIFIQUE",
    "messageErreur": "Message lisible décrivant le problème"
  }
}
```

---

### 1.3 API des Actions (Requêtes & Réponses)

> **Note :** Les tableaux ci-dessous décrivent le contenu de l'objet `"data"` pour les requêtes du client et les réponses de succès du serveur. En cas d'erreur, le serveur renverra toujours le format d'erreur standard décrit au point 1.2.

- ### mainID = 1 : Authentification

Gestion de la connexion et de l'inscription des joueurs.

| SubID | Action | Payload Envoyé (`data` Client) | Payload Reçu (`data` Serveur) |
| --- | --- | --- | --- |
| **1** | `LOGIN` | `{ "username": "...", "password": "..." }` | `{ "clientID": int }` |
| **2** | `LOGOUT` | `{}` | `{}` |
| **3** | `REGISTER` | `{ "username": "...", "password": "..." }` | `{ "clientID": int }` |

- ### mainID = 2 : Lobby

Gestion des salons d'attente avant le lancement d'une partie.

| SubID | Action | Payload Envoyé (`data` Client) | Payload Reçu (`data` Serveur) |
| --- | --- | --- | --- |
| **1** | `CREATE_LOBBY` | `{ "lobbyName": "...", "mapID": int, "maxPlayers": int }` | `{ "lobbyID": int }` |
| **2** | `JOIN_LOBBY` | `{ "lobbyID": int, "username": "..." }` | `{ "players": [ { "clientID": int, "username": "..." } ] }` |
| **3** | `LEAVE_LOBBY` | `{}` | `{}` |
| **4** | `START_GAME` | `{}` | `{}` |

- ### mainID = 3 : Game (Jeu)

Actions réalisables par un joueur durant son tour de jeu.

| SubID | Action | Payload Envoyé (`data` Client) | Payload Reçu (`data` Serveur) |
| --- | --- | --- | --- |
| **1** | `ROLL_DICE` | `{}` | `{}` |
| **2** | `BUY_PROPERTY` | `{ "propertyID": int }` | `{}` |
| **3** | `END_TURN` | `{}` | `{}` |

---

## 2. Server Push / Événements (MainID = 4)

Les messages `SERVER_PUSH` sont envoyés par le serveur de sa propre initiative (sans requête préalable du client), généralement pour mettre à jour l'état du jeu ou notifier les joueurs d'une action.

- ### subID = 1 : SNAPSHOT

Une "photo complète" de l'état du jeu (utilisée lors du démarrage de la partie, d'une reconnexion, ou d'une resynchronisation globale).

```json
{
  "mainID": 4,
  "subID": 1,
  "erreur": false,
  "data": {
    "lobbyID": 99,
    "state": { 
      // Etat du jeu complet
    }
  }
}
```

- ### subID = 2 : EVENT

Un message court diffusé (broadcast) décrivant un changement d'état précis en temps réel.

```json
{
  "mainID": 4,
  "subID": 2,
  "erreur": false,
  "data": {
    "lobbyID": 99,
    "eventType": "PLAYER_JOINED",
    "payload": {
      // Nouveau évèvenement du jeu
    }
  }
}
```

- **Liste des `eventType` (subID = 2)**

| ID Numérique | Event Type (`eventType`) | Description (Contexte et déclencheur) | Payload suggéré côté Client |
| --- | --- | --- | --- |
| **Système & Partie** |  |  |  |
| **0** | `PLAYER_JOINED` | Un nouveau joueur a rejoint le lobby. | `{ "clientID": int, "username": string }` |
| **1** | `PLAYER_LEFT` | Un joueur a quitté (lobby ou abandon en jeu). | `{ "clientID": int }` |
| **2** | `GAME_STARTED` | La partie commence (le plateau s'affiche). | `{}` |
| **3** | `GAME_ENDED` | La partie est terminée (un seul survivant). | `{ "winnerID": int }` |
| **Tour & Déplacement** |  |  |  |
| **4** | `TURN_CHANGED` | C'est au tour d'un nouveau joueur. | `{ "currentClientID": int }` |
| **5** | `DICE_ROLLED` | Les dés ont été lancés. | `{ "clientID": int, "dice1": int, "dice2": int}` |
| **6** | `PLAYER_MOVED` | Un pion s'est déplacé sur le plateau. | `{ "clientID": int, "newPosition": int }` |
| **7** | `PASSED_GO` | Un joueur est passé par la case Départ. | `{ "clientID": int, "amountReceived": 200 }` |
| **Propriétés (Sans enchères/hypothèques)** |  |  |  |
| **8** | `PROPERTY_BOUGHT` | Une propriété a été acquise par un joueur. | `{ "clientID": int, "propertyID": int, "price": int }` |
| **9** | `HOUSE_BUILT` | Une maison a été construite. | `{ "propertyID": int, "totalHouses": int }` |
| **10** | `HOTEL_BUILT` | Un hôtel a été construit (remplace les maisons). | `{ "propertyID": int }` |
| **Argent & Transactions** |  |  |  |
| **11** | `RENT_PAID` | Un joueur a payé un loyer à un propriétaire. | `{ "fromClientID": int, "toClientID": int, "amount": int }` |
| **12** | `TAX_PAID` | Un joueur a payé une taxe (Luxe / Impôts). | `{ "clientID": int, "amount": int }` |
| **Cartes & Prison** |  |  |  |
| **13** | `CARD_DRAWN` | Une carte Chance / Caisse de comm. a été tirée. | `{ "clientID": int, "cardType": string, "description": string }` |
| **14** | `WENT_TO_JAIL` | Un joueur est envoyé en prison (directement). | `{ "clientID": int }` |
| **15** | `GOT_OUT_OF_JAIL` | Un joueur sort de prison (double, carte ou paie). | `{ "clientID": int, "method": string }` |
| **Fin de vie** |  |  |  |
| **16** | `PLAYER_BANKRUPT` | Un joueur n'a plus d'argent et est éliminé. | `{ "clientID": int, "bankruptedBy": int }` |

---

## 3. Annexe : Dictionnaire des Codes d'Erreur

Codes pouvant être renvoyés dans le champ `"codeErreur"` en cas d'échec d'une requête (`erreur: true`).

| Catégorie | Code d'erreur | Explication |
| --- | --- | --- |
| **Général** | `BAD_JSON` | Le format JSON envoyé est invalide ou corrompu. |
|  | `VALIDATION_ERROR` | Les données envoyées sont incomplètes ou mal typées. |
|  | `UNKNOWN_MESSAGE` | Le MainID ou SubID n'est pas reconnu par le serveur. |
|  | `INTERNAL_ERROR` | Erreur critique inattendue côté serveur. |
| **Authentification** | `AUTH_INVALID` | Identifiant ou mot de passe incorrect. |
|  | `AUTH_REQUIRED` | Action refusée : l'utilisateur n'est pas connecté. |
|  | `USERNAME_TAKEN` | Inscription refusée : ce nom d'utilisateur existe déjà. |
| **Lobby** | `LOBBY_NOT_FOUND` | Le salon demandé n'existe pas ou plus. |
|  | `LOBBY_FULL` | Impossible de rejoindre : le salon a atteint sa limite de joueurs. |
|  | `ALREADY_IN_LOBBY` | Le joueur est déjà présent dans un salon. |
|  | `NOT_LOBBY_OWNER` | Action refusée : seul le créateur du salon a les droits. |
|  | `NOT_ENOUGH_PLAYERS` | Lancement impossible : pas assez de joueurs dans le salon. |
| **Game (Jeu)** | `NOT_IN_GAME` | Le joueur n'est associé à aucune partie active. |
|  | `NOT_YOUR_TURN` | Action refusée : ce n'est pas le tour de ce joueur. |
|  | `INVALID_ACTION` | L'action demandée n'est pas permise dans ce contexte. |
|  | `INSUFFICIENT_FUNDS` | Le joueur n'a pas assez d'argent pour cette transaction. |
|  | `PROPERTY_NOT_FOR_SALE` | Cette propriété est déjà possédée ou ne peut pas être achetée. |

