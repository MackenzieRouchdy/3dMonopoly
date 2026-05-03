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
	Reseau.joueur_ready.connect(_on_joueur_ready)
		  # ← NOUVEAU
	
	rdy_button.pressed.connect(_on_rdy_button_pressed)


# ====================== VÉRIFICATION TOUS PRÊTS ======================
func are_all_players_ready() -> bool:
	if Global.lobby_players.is_empty():
		print("❌ are_all_players_ready → Liste des joueurs vide")
		return false
	
	print("🔍 Vérification tous prêts - Joueurs dans le lobby :", Global.lobby_players.size())
	
	for player in Global.lobby_players:
		var client_id = int(player.get("clientID", -1))
		var is_ready = ready_players.get(client_id, false)
		
		print("   → Joueur", client_id, "est prêt :", is_ready)
		
		if not is_ready:
			return false  # Au moins un joueur n'est pas prêt
	
	print("🎉 TOUS LES JOUEURS SONT PRÊTS !")
	return true
	
	# ====================== REMPLIR Global.joueurs ======================
func _populate_global_joueurs() -> void:
	Global.joueurs.clear()
	for player in Global.lobby_players:
		var client_id = player.get("clientID", -1)
		if client_id != -1:
			Global.joueurs.append(int(client_id))
	
	print("📋 Global.joueurs rempli avec ", Global.joueurs.size(), " joueurs : ", Global.joueurs)
# ====================== VUE INITIALE ======================
func _setup_host_view() -> void:
	if Global.lobby_players.is_empty():
		Global.lobby_players = [{"clientID": Global.my_client_id, "username": Global.my_username}]
	
	_update_players_list()
	_update_ready_statuses()

func _setup_non_host_view() -> void:
	_update_players_list()
	_update_ready_statuses()
# ====================== MISE À JOUR LISTE JOUEURS ======================
func _update_players_list() -> void:
	var players = Global.lobby_players
	
	# Liste des containers pour les joueurs 2, 3 et 4
	var containers = [null, player2_container, player3_container, player4_container]
	
	for i in range(4):
		if i < players.size():
			var player_data = players[i]
			var username = player_data.get("username", "Joueur " + str(player_data.get("clientID", i+1)))
			
			# Mise à jour du pseudo
			if i == 0:
				player1_pseudo.text = username
			else:
				var pseudo_label = containers[i].get_node_or_null("MarginContainer/ElementsPlayer/VBoxContainer/pseudo")
				if pseudo_label:
					pseudo_label.text = username
				containers[i].visible = true
		else:
			# Aucun joueur à cet emplacement → on cache le container
			if i > 0 and containers[i]:
				containers[i].visible = false

# ====================== MISE À JOUR STATUT READY ======================
# ====================== MISE À JOUR STATUT READY ======================
# ====================== MISE À JOUR STATUT READY (VERSION CORRIGÉE) ======================
func _update_ready_statuses() -> void:
	var ready_labels = [
		player1_ready_status,
		player2_ready_status,
		player3_ready_status,
		player4_ready_status
	]
	
	# 1. On remet tout à "En attente"
	for label in ready_labels:
		if label:
			label.text = "En attente"
			label.modulate = Color(0.7, 0.7, 0.7)
	
	# 2. On met "Prêt" en vert pour les bons joueurs (recherche par clientID)
	for i in range(Global.lobby_players.size()):
		if i >= ready_labels.size() or ready_labels[i] == null:
			continue
			
		var client_id = int(Global.lobby_players[i].get("clientID", -1))  # conversion en int
		if client_id != -1 and ready_players.get(client_id, false):
			var label = ready_labels[i]
			label.text = "Prêt"
			label.modulate = Color(0.0, 1.0, 0.0)   # Vert
# ====================== ÉVÉNEMENTS RÉSEAU ======================
func _on_joueur_rejoint_lobby(client_id: int, username: String, is_ready: bool, player_class: int) -> void:
	Global.lobby_players.append({
		"clientID": client_id, 
		"username": username,
		"ready": is_ready # On stocke l'info dans le Global au cas où
	})
	if player_class == 1:
		Global.classe1.append(client_id)
	elif player_class == 2:
		Global.classe2.append(client_id)
	elif player_class == 3:
		Global.class3.append(client_id)

		
	_update_players_list()

func _on_joueur_quitte_lobby(client_id: int) -> void:
	Global.lobby_players = Global.lobby_players.filter(func(p): return p.clientID != client_id)
	_update_players_list()

# ====================== NOUVEAU : ÉVÉNEMENT READY ======================
func _on_joueur_ready(client_id_float) -> void:
	var client_id = int(client_id_float)   # Conversion obligatoire (le serveur envoie des floats)
	
	ready_players[client_id] = true
	print("✅ Signal READY reçu pour le joueur", client_id, "sur ce client")
	
	_update_ready_statuses()
	
	# Vérification finale
	if are_all_players_ready():
		print("🚀 LANCEMENT DE LA PARTIE...")
		_populate_global_joueurs()
		print(Global.joueurs)
		var err = get_tree().change_scene_to_file("res://main.tscn")
		if err != OK:
			push_error("❌ Erreur changement de scène : " + str(err))



# ====================== BOUTON READY ======================
func _on_rdy_button_pressed() -> void:
	var request = {
		"mainID": 2,
		"subID": 4,
		"clientID": Global.my_client_id,
		"data": {
			"matchID": Global.current_match_id,
			"classID": Global.select_classe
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
	
