extends Node

# --- Infos Joueur ---
# Id donné par le server après le login
var my_client_id : int = -1

# Pseudo du joueur
var my_username : String = ""

# --- Infos Session ---
# L'ID de la partie actuelle reçu après create lobby ou join lobby
var current_match_id : int = -1

var joueurs: Array = [] #Liste des client ID à récup dans le lobby

var is_host : bool = false

var positions_joueurs := {}  # { client_id: position }
# À initialiser au SNAPSHOT ou au GAME_STARTED

var proprietes_joueurs: Dictionary = {}  # { property_id: client_id }
