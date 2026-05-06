# LobbyJoin.gd
extends Control

@onready var code_line_edit: LineEdit = $MainPanel/MarginContainer/Content/CodeSection/CodeLineEdit

func _ready() -> void:
	# Connexion au signal (qui envoie maintenant tout le dictionnaire "data")
	if not Reseau.lobby_rejoint.is_connected(_on_lobby_rejoint):
		Reseau.lobby_rejoint.connect(_on_lobby_rejoint)

	# ── Style du champ de code : fond sombre, bordure dorée, coins arrondis ──
	var style := StyleBoxFlat.new()
	style.bg_color                   = Color(0.07, 0.07, 0.11, 0.95)
	style.border_color               = Color(0.95, 0.78, 0.10)
	style.set_border_width_all(2)
	style.set_corner_radius_all(8)
	style.content_margin_left        = 14
	style.content_margin_right       = 14
	style.content_margin_top         = 10
	style.content_margin_bottom      = 10
	code_line_edit.add_theme_stylebox_override("normal", style)

	var style_focus := style.duplicate() as StyleBoxFlat
	style_focus.border_color = Color(1.0, 0.92, 0.35)
	style_focus.set_border_width_all(3)
	code_line_edit.add_theme_stylebox_override("focus", style_focus)

	code_line_edit.add_theme_color_override("font_color",             Color(1.0, 1.0, 1.0))
	code_line_edit.add_theme_color_override("font_placeholder_color", Color(0.55, 0.55, 0.55))

	code_line_edit.grab_focus()

# ==================== BOUTON REJOINDRE ====================
func _on_join_button_pressed() -> void:
	SoundManager.play_clique()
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

# ==================== RÉCEPTION DU SIGNAL (LobbyJoin.gd) ====================
func _on_lobby_rejoint(lobby_data: Dictionary) -> void:
	print("✅ Lobby rejoint avec succès ! Configuration de Global...")
	
	# 1. Nettoyage de sécurité
	Global.lobby_players.clear()
	Global.classe1.clear()
	Global.classe2.clear()
	Global.classe3.clear()
	
	# 2. Remplissage des paramètres (Conversion int pour éviter le bug des floats)
	Global.current_map_name = str(int(lobby_data.get("mapID", 0)))
	Global.number_turn      = int(lobby_data.get("numberTurn", 999))
	Global.argent_depart    = int(lobby_data.get("moneyStart", 1500))
	Global.lobby_players    = lobby_data.get("players", [])
	
	# 3. Distribution immédiate des joueurs dans les tableaux de classes
	for p in Global.lobby_players:
		var c_id = int(p.get("clientID", -1))
		var class_id = int(p.get("classID", 0))
		
		match class_id:
			1: Global.classe1.append(c_id)
			2: Global.classe2.append(c_id)
			3: Global.classe3.append(c_id)
	
	print("📋 Données Global prêtes. Changement de scène...")
	
	# 4. Changement de scène
	var err = get_tree().change_scene_to_file("res://scenes/Menu/LobbyScreen.tscn")
	if err != OK:
		push_error("❌ Erreur changement de scène : " + str(err))

# ==================== BOUTON RETOUR ====================
func _on_back_button_pressed() -> void:
	SoundManager.play_clique_negatif()
	$".".hide()
