extends Control

# ====================== RÉFÉRENCES ======================
@onready var code_value: Label = $MainPanel/MarginContainer/Content/Info/InfoPanel/GameCodeSection/CodeValue
@onready var turn_value: Label = $MainPanel/MarginContainer/Content/Info/InfoPanel/GameSettings/HBoxContainer/TurnValue
@onready var money_value: Label = $MainPanel/MarginContainer/Content/Info/InfoPanel/GameSettings/HBoxContainer2/MoneyValue

@onready var player1_pseudo: Label = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player1/MarginContainer/ElementsPlayer/VBoxContainer/pseudo
@onready var player2_container = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player2
@onready var player3_container = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player3
@onready var player4_container = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player4

@onready var rdy_button: TextureButton = $MainPanel/MarginContainer/Content/Info/InfoPanel/MarginContainer/Control/Rdy

# Pour savoir qui est prêt (clientID → est prêt)
var ready_players: Dictionary = {}

func _ready() -> void:
	# Test temporaire
	_test_populate_lobby(true)
	
	print("🚀 LobbyScreen chargée - Hôte :", Global.is_host)
	
	code_value.text = str(Global.current_match_id) if Global.current_match_id != -1 else "-----"
	turn_value.text = "Illimité" if Global.number_turn == 999 or Global.number_turn == -1 else str(Global.number_turn) + " tours"
	money_value.text = str(Global.argent_depart) + " M"
	
	if Global.is_host:
		_setup_host_view()
	else:
		_setup_non_host_view()
	
	# Connexions des signaux
	Reseau.joueur_rejoint_lobby.connect(_on_joueur_rejoint_lobby)
	Reseau.joueur_quitte_lobby.connect(_on_joueur_quitte_lobby)
	Reseau.joueur_ready.connect(_on_joueur_ready)          # ← NOUVEAU
	
	rdy_button.pressed.connect(_on_rdy_button_pressed)

# ====================== VUE INITIALE ======================
func _setup_host_view() -> void:
	player1_pseudo.text = Global.my_username
	player2_container.visible = false
	player3_container.visible = false
	player4_container.visible = false

func _setup_non_host_view() -> void:
	_update_players_list()

# ====================== MISE À JOUR LISTE JOUEURS ======================
func _update_players_list() -> void:
	var players = Global.lobby_players
	var player_nodes = [player1_pseudo, player2_container, player3_container, player4_container]
	
	for i in range(4):
		if i == 0:
			var label = player1_pseudo
			if i < players.size():
				label.text = players[i].get("username", "Joueur")
			continue
		
		var container = player_nodes[i]
		if container == null: continue
		
		var pseudo_label = container.get_node_or_null("MarginContainer/ElementsPlayer/VBoxContainer/pseudo")
		
		if i < players.size():
			var p = players[i]
			if pseudo_label:
				pseudo_label.text = p.get("username", "Joueur")
			container.visible = true
		else:
			container.visible = false

# ====================== ÉVÉNEMENTS RÉSEAU ======================
func _on_joueur_rejoint_lobby(client_id: int, username: String) -> void:
	Global.lobby_players.append({"clientID": client_id, "username": username})
	_update_players_list()

func _on_joueur_quitte_lobby(client_id: int) -> void:
	Global.lobby_players = Global.lobby_players.filter(func(p): return p.clientID != client_id)
	_update_players_list()

# ====================== NOUVEAU : ÉVÉNEMENT READY ======================
func _on_joueur_ready(client_id: int) -> void:
	ready_players[client_id] = true
	print("✅ Joueur ", client_id, " est prêt")
	

# ====================== BOUTON READY ======================
func _on_rdy_button_pressed() -> void:
	var request = {
		"mainID": 2,
		"subID": 4,
		"clientID": Global.my_client_id,
		"data": {
			"matchID": Global.current_match_id
		}
	}
	Reseau.send_data(request)
	print("📤 Ready envoyé au serveur")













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
	
