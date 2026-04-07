# LobbyJoin.gd
extends Control

@onready var code_line_edit: LineEdit = $MainPanel/MarginContainer/Content/CodeSection/CodeLineEdit
@onready var join_button: Button = $MainPanel/MarginContainer/Content/JoinButton

func _ready() -> void:
	if not Reseau.lobby_rejoint.is_connected(_on_lobby_rejoint):
		Reseau.lobby_rejoint.connect(_on_lobby_rejoint)
	
	code_line_edit.grab_focus()

# ==================== BOUTON REJOINDRE ====================
func _on_join_button_pressed() -> void:
	var code_text = code_line_edit.text.strip_edges()
	
	if code_text == "" or not code_text.is_valid_int():
		print("❌ Code du lobby invalide !")
		return
	
	var match_id = int(code_text)
	
	# On stocke immédiatement le match_id
	Global.current_match_id = match_id
	Global.is_lobby_host = false
	Global.lobby_players.clear()          # on vide l'ancienne liste avant de rejoindre
	
	
	# Envoi de la requête JOIN_LOBBY
	var request_data = {
		"mainID": 2,
		"subID": 3,
		"clientID": Global.my_client_id,
		"data": {
			"matchID": match_id,
			"username": Global.my_username
		}
	}
	
	Reseau.send_data(request_data)
	print("➡️ Demande de rejoindre le lobby ", match_id)

# ==================== RÉCEPTION DU SIGNAL ====================
func _on_lobby_rejoint(players: Array) -> void:
	print("✅ Lobby rejoint avec succès ! Joueurs reçus : ", players)
	
	Global.lobby_players = players         
	
	# Changement de scène vers le lobby d'attente
	var err = get_tree().change_scene_to_file("res://scenes/Menu/LobbyScreen.tscn")
	if err != OK:
		push_error("❌ Erreur changement de scène : " + str(err))

# ==================== BOUTON RETOUR ====================
func _on_back_button_pressed() -> void:
	queue_free()
