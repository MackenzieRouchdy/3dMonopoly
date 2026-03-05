### Protocol

## LOGIN

### Client -> Serveur 
```json 
{
    "mainID": 1,
    "subID": 1,
    "clientID": 0,
    "data": {
        "username":"...",
        "password": "..."
    }
}
```
### Serveur -> Client (Succès)
```json
{
    "mainID": 1, 
    "subID": 1, 
    "erreur": false, 
    "data": {
        "clientID": 42
    }
}
```


### Serveur -> Client (Erreur)
```json
{
    "mainID": 1, 
    "subID": 1, 
    "erreur": true, 
    "data": {
        "codeErreur": "AUTH_INVALID",
        "messageErreur": "Identifiant ou mot de passe incorrect."
    }
}
```