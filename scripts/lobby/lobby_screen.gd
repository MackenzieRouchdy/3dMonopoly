# LobbyScreen.gd
extends Control

# ====================== RÉFÉRENCES AUX NODES ======================
@onready var code_value: Label = $MainPanel/MarginContainer/Content/Info/InfoPanel/GameCodeSection/CodeValue

@onready var turn_value: Label = $MainPanel/MarginContainer/Content/Info/InfoPanel/GameSettings/HBoxContainer/TurnValue
@onready var money_value: Label = $MainPanel/MarginContainer/Content/Info/InfoPanel/GameSettings/HBoxContainer2/MoneyValue

@onready var player1_pseudo: Label = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player1/MarginContainer/ElementsPlayer/VBoxContainer/pseudo

@onready var player2_container = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player2
@onready var player3_container = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player3
@onready var player4_container = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player4

func _ready() -> void:
	# ====================== TEST (à enlever plus tard) ======================
	#_test_populate_lobby(true)        # ← true = mode HÔTE
	# _test_populate_lobby(false)     # ← false = mode JOUEUR (décommente pour tester l'autre mode)
	
	print("🚀 LobbyScreen chargée - Hôte :", Global.is_host)
	
	# 1. Code du lobby (visible pour tout le monde)
	code_value.text = str(Global.current_match_id) if Global.current_match_id != -1 else "-----"
	
	# 2. Paramètres de la partie
	turn_value.text = "Illimité" if Global.number_turn == 999 or Global.number_turn == -1 else str(Global.number_turn) + " tours"
	money_value.text = str(Global.argent_depart) + " M"
	
	# 3. Affichage selon le rôle
	if Global.is_host:
		_setup_host_view()
	else:
		_setup_non_host_view()

# ====================== CONFIGURATION HÔTE ======================
func _setup_host_view() -> void:
	player1_pseudo.text = Global.my_username
	
	player2_container.visible = false
	player3_container.visible = false
	player4_container.visible = false
	
	print("👑 Mode HÔTE initialisé")

# ====================== CONFIGURATION NON-HÔTE ======================
func _setup_non_host_view() -> void:
	var players = Global.lobby_players
	var containers = [player1_pseudo, player2_container, player3_container, player4_container]
	
	for i in range(players.size()):
		var player_data = players[i]
		var username = player_data.get("username", "Joueur " + str(player_data.get("clientID", i+1)))
		
		if i == 0:
			player1_pseudo.text = username
		elif i == 1 and player2_container:
			var p2_pseudo = player2_container.get_node_or_null("MarginContainer/ElementsPlayer/VBoxContainer/pseudo")
			if p2_pseudo: p2_pseudo.text = username
			player2_container.visible = true
		elif i == 2 and player3_container:
			var p3_pseudo = player3_container.get_node_or_null("MarginContainer/ElementsPlayer/VBoxContainer/pseudo")
			if p3_pseudo: p3_pseudo.text = username
			player3_container.visible = true
		elif i == 3 and player4_container:
			var p4_pseudo = player4_container.get_node_or_null("MarginContainer/ElementsPlayer/VBoxContainer/pseudo")
			if p4_pseudo: p4_pseudo.text = username
			player4_container.visible = true
	
	print("👥 Mode JOUEUR initialisé avec ", players.size(), " joueur(s)")



















# ==================== FONCTION DE TEST (à supprimer plus tard) ====================
func _test_populate_lobby(is_host_mode: bool = true) -> void:
	# Données de base
	Global.current_match_id = 123456
	Global.number_turn = 999                  # Illimité
	Global.argent_depart = 2500
	
	if is_host_mode:
		# === MODE HÔTE ===
		Global.is_host = true
		Global.my_username = "ScapinLeo"
		
		Global.lobby_players = [
			{"clientID": Global.my_client_id, "username": "ScapinLeo"}
		]
		
		print("🧪 TEST MODE HÔTE activé")
		
	else:
		# === MODE JOUEUR (non-hôte) ===
		Global.is_host = false
		Global.my_username = "ScapinLeo"
		
		Global.lobby_players = [
			{"clientID": 7,  "username": "Alice"},
			{"clientID": 12, "username": "ScapinLeo"},
			{"clientID": 19, "username": "Bob"},
			{"clientID": 24, "username": "Charlie"}
		]
		print("🧪 TEST MODE JOUEUR (4 joueurs) activé")
	
