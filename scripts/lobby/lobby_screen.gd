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


@onready var player1_ready_status: Label = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player1/MarginContainer/ElementsPlayer/VBoxContainer/readystatus
@onready var player2_ready_status: Label = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player2/MarginContainer/ElementsPlayer/VBoxContainer/readystatus
@onready var player3_ready_status: Label = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player3/MarginContainer/ElementsPlayer/VBoxContainer/readystatus
@onready var player4_ready_status: Label = $MainPanel/MarginContainer/Content/PlayersPanel/Panel/MarginContainer/PlayersContainer/Player4/MarginContainer/ElementsPlayer/VBoxContainer/readystatus
# Pour savoir qui est prêt (clientID → est prêt)
var ready_players: Dictionary = {}

func _ready() -> void:
	# Test temporaire
	#_test_populate_lobby(false)
	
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
	if Global.lobby_players.is_empty():
		Global.lobby_players = [{"clientID": Global.my_client_id, "username": Global.my_username}]
	
	_update_players_list()
	_update_ready_statuses()          # ← important

func _setup_non_host_view() -> void:
	_update_players_list()
	_update_ready_statuses()

# ====================== MISE À JOUR LISTE JOUEURS ======================
func _update_players_list() -> void:
	var players = Global.lobby_players
	
	# Liste des labels pseudo (Player1 à Player4)
	var pseudo_labels = [
		player1_pseudo,
		player2_container.get_node_or_null("MarginContainer/ElementsPlayer/VBoxContainer/pseudo") if player2_container else null,
		player3_container.get_node_or_null("MarginContainer/ElementsPlayer/VBoxContainer/pseudo") if player3_container else null,
		player4_container.get_node_or_null("MarginContainer/ElementsPlayer/VBoxContainer/pseudo") if player4_container else null
	]
	
	var containers = [null, player2_container, player3_container, player4_container]
	
	for i in range(4):
		if i < players.size():
			var username = players[i].get("username", "Joueur " + str(players[i].get("clientID", i+1)))
			
			# Mise à jour du pseudo
			if pseudo_labels[i]:
				pseudo_labels[i].text = username
			
			# Affichage du container (Player1 est toujours visible)
			if i > 0 and containers[i]:
				containers[i].visible = true
		else:
			# Aucun joueur à cet emplacement
			if i > 0 and containers[i]:
				containers[i].visible = false

# ====================== MISE À JOUR STATUT READY ======================
# ====================== MISE À JOUR STATUT READY ======================
func _update_ready_statuses() -> void:
	var ready_labels = [
		player1_ready_status,
		player2_ready_status,
		player3_ready_status,
		player4_ready_status
	]
	
	for i in range(4):                                   # On boucle sur les 4 slots
		if i >= ready_labels.size() or ready_labels[i] == null:
			continue
			
		var label = ready_labels[i]
		var client_id = -1
		
		# Récupère le clientID du joueur à cet emplacement
		if i < Global.lobby_players.size():
			client_id = Global.lobby_players[i].get("clientID", -1)
		
		if client_id != -1 and ready_players.get(client_id, false):
			# Joueur prêt
			label.text = "Prêt"
			label.modulate = Color(0.0, 1.0, 0.0)     # Vert
		else:
			# Joueur non prêt
			label.text = "En attente"                 # ← change ici si tu veux autre chose
			label.modulate = Color(0.7, 0.7, 0.7)     # Gris clair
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
	_update_ready_statuses()
	print("✅ Joueur", client_id, "est prêt")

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
	ready_players[Global.my_client_id] = true
	_update_players_list()
	_update_ready_statuses()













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
		Global.my_client_id = 12
		
		Global.lobby_players = [
			{"clientID": 7,  "username": "Alice"},
			{"clientID": 12, "username": "ScapinLeo"},
			{"clientID": 19, "username": "Bob"},
			{"clientID": 24, "username": "Charlie"}
		]
		print("🧪 TEST MODE JOUEUR (4 joueurs) activé")
	
