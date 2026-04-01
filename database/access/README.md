# Access (couche base de données)

## Description

Le dossier `access/` contient tout le code qui permet de communiquer avec la base de données PostgreSQL.

On a uniquement du code pour :
- lire des données  
- insérer  
- mettre à jour  
- supprimer  

---

## Organisation

### 1. Database

Fichiers : `Database.hpp / Database.cpp`

Permet d’avoir une **connexion unique** à la base.

Méthode principale :  
`Database::getConnection()`

Tous les repositories utilisent cette connexion.

---

### 2. Structures (models)

Ces fichiers représentent les tables de la base.

#### `User.hpp`
- id  
- user_name  
- password_hash  
- created_at  
- last_login  

#### `Game.hpp`
- id  
- creator_id  
- code  
- status (IN_LOBBY, IN_GAME, FINISHED)  
- created_at  
- ended_at  

#### `Result.hpp`
- id  
- game_id  
- user_id  
- rank  
- final_amount  
- created_at  

#### `UserStats.hpp`
- user_id  
- games_played  
- games_won  
- level  
- last_game  

---

## Repositories

Principe :  
1 repository = 1 table

---
### UserRepository

Gère la table `app_user`.

Méthodes principales :
- `findById` : retourne un `User` si trouvé, sinon `nullopt`  
- `findByUsername` : retourne un `User` si trouvé, sinon `nullopt`  
- `login` : retourne un `User` si les identifiants sont corrects, sinon `nullopt`  
- `createUser` : retourne `true` si création réussie, sinon `false`  
- `createUserAndReturnId` : retourne l’id du user créé, sinon `-1`  
- `updateLastLogin` : retourne `true` si la mise à jour a réussi  

---

### GameRepository

Gère la table `game`.

Méthodes principales :
- `createGame` : retourne l’id de la partie créée, sinon `-1`  
- `findById` : retourne une `Game` si trouvée, sinon `nullopt`  
- `findByCode` : retourne une `Game` si trouvée, sinon `nullopt`  
- `findByStatus` : retourne un `vector<Game>` (liste de parties)  
- `findByCreatorId` : retourne un `vector<Game>`  
- `updateStatus` : retourne `true` si la mise à jour a réussi  
- `setEndedAtNow` : retourne `true` si la date de fin a été mise à jour  
- `exists` : retourne `true` si la partie existe  
- `isJoinable` : retourne `true` si la partie est en lobby  
- `deleteGame` : retourne `true` si la suppression a réussi  

---

### ResultRepository

Gère la table `result`.

Utilisé surtout à la fin d’une partie.

Méthodes principales :
- `createResult` : retourne l’id du résultat créé, sinon `-1`  
- `findById` : retourne un `Result` si trouvé, sinon `nullopt`  
- `findByGameId` : retourne un `vector<Result>` trié par rang  
- `findByUserId` : retourne un `vector<Result>` (historique joueur)  
- `exists` : retourne `true` si le résultat existe  
- `deleteResult` : retourne `true` si la suppression a réussi  

---

### UserStatsRepository

Gère la table `user_stats`.

Méthodes principales :
- `createUserStats` : retourne `true` si création réussie  
- `findByUserId` : retourne un `UserStats` si trouvé, sinon `nullopt`  
- `updateGamesPlayed` : retourne `true` si la mise à jour a réussi  
- `updateGamesWon` : retourne `true` si la mise à jour a réussi  
- `updateLevel` : retourne `true` si la mise à jour a réussi  
- `updateLastGameNow` : retourne `true` si la date a été mise à jour  
- `incrementGamesPlayed` : retourne `true` si incrément réussi  
- `incrementGamesWon` : retourne `true` si incrément réussi  
- `exists` : retourne `true` si les stats existent  
- `deleteByUserId` : retourne `true` si la suppression a réussi  

---

## DatabaseManager

Classe qui regroupe tout :
- User  
- Game  
- Result  
- UserStats  

---

## Exemple d’utilisation

### Login
```cpp
auto user = UserRepository::login(username, password);