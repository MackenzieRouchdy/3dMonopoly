# LobbyJoin.gd
extends Control

@onready var code_line_edit: LineEdit = $MainPanel/MarginContainer/Content/CodeSection/CodeLineEdit
@onready var join_button: TextureButton = $MainPanel/MarginContainer/Content/JoinButton

func _ready() -> void:
	# Connexion au signal (qui envoie maintenant tout le dictionnaire "data")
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
	
	# On stocke immédiatement ce qu’on connaît
	Global.current_match_id = match_id
	Global.is_host = false                     # On n'est PAS l'hôte
	Global.lobby_players.clear()               # On vide avant de recevoir les vraies données
	
	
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
func _on_lobby_rejoint(lobby_data: Dictionary) -> void:
	print("✅ Lobby rejoint avec succès ! Données reçues : ", lobby_data)
	
	# === On remplit exactement tes variables Global ===
	Global.current_map_name = str(lobby_data.get("mapID", 0))          # conversion en String car ta variable est String
	Global.number_turn      = lobby_data.get("numberTurn", 999)        # 999 = Illimité (comme dans ton Global)
	Global.argent_depart    = lobby_data.get("moneyStart", 1500)
	Global.lobby_players    = lobby_data.get("players", [])
	
	print("📋 Données stockées dans Global :")
	print("   • Map :", Global.current_map_name)
	print("   • Tours :", Global.number_turn)
	print("   • Argent de départ :", Global.argent_depart)
	print("   • Joueurs reçus :", Global.lobby_players.size())
	
	# Changement de scène
	var err = get_tree().change_scene_to_file("res://scenes/Menu/LobbyScreen.tscn")
	if err != OK:
		push_error("❌ Erreur changement de scène : " + str(err))

# ==================== BOUTON RETOUR ====================
func _on_back_button_pressed() -> void:
	var err = get_tree().change_scene_to_file("res://main_menu_v2.tscn")
	if err != OK:
		push_error("Erreur changement de scène : " + str(err))
