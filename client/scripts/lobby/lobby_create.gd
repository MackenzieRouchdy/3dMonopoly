# CreateLobbyMenu.gd
extends Control

# Variables de sélection actuelles
var selected_tours: int = -1
var selected_money: int = 1500
var selected_map_id: int = 0

# Références aux TextureButtons (tes chemins exacts)
@onready var tours_buttons: Array[TextureButton] = [
	$MainPanel/Content/ToursSection/ToursContainer/ilimite/ilimite_button,
	$"MainPanel/Content/ToursSection/ToursContainer/20tours/20tours_button",
	$"MainPanel/Content/ToursSection/ToursContainer/30tours/30tours_button",
	$"MainPanel/Content/ToursSection/ToursContainer/40tours/40tours_button",
	$"MainPanel/Content/ToursSection/ToursContainer/50tours/50tours_button"
]

@onready var money_buttons: Array[TextureButton] = [
	$"MainPanel/Content/ArgentSection/ArgentContainer/argent1000/1000_button",
	$"MainPanel/Content/ArgentSection/ArgentContainer/argent1500/1500_button",
	$"MainPanel/Content/ArgentSection/ArgentContainer/argent200/2000_button",
	$"MainPanel/Content/ArgentSection/ArgentContainer/argent3000/3000_button"
]

@onready var create_button: TextureButton = $MainPanel/Content/CreateButton/Create

func _ready() -> void:
	update_tours_selection(-1)
	update_money_selection(1500)
	
	# Connexion du signal du réseau
	if not Reseau.lobby_cree.is_connected(_on_lobby_cree):
		Reseau.lobby_cree.connect(_on_lobby_cree)


# ==================== FONCTIONS APPELÉES PAR LES SIGNAUX ====================
func _on_tours_button_pressed(tours: int) -> void:
	SoundManager.play_clique()
	update_tours_selection(tours)

func _on_money_button_pressed(amount: int) -> void:
	SoundManager.play_clique()
	update_money_selection(amount)

func _on_close_pressed() -> void:
	queue_free()

# ==================== MISE À JOUR VISUELLE TOURS ====================
func update_tours_selection(tours: int) -> void:
	selected_tours = tours
	
	_reset_all_tours()
	
	for btn in tours_buttons:
		if (tours == -1 and btn.name == "ilimite_button") or \
		   (tours != -1 and btn.name.begins_with(str(tours) + "tours")):
			btn.get_parent().set_selected(true) # On dit au parent de s'allumer
			break

# ==================== MISE À JOUR VISUELLE ARGENT ====================
func update_money_selection(amount: int) -> void:
	selected_money = amount
	
	_reset_all_money()
	
	for btn in money_buttons:
		if btn.name.begins_with(str(amount)):
			btn.get_parent().set_selected(true) # On dit au parent de s'allumer
			break

# ==================== FONCTIONS HELPER ====================
func _reset_all_tours() -> void:
	for btn in tours_buttons:
		if btn.get_parent().has_method("set_selected"):
			btn.get_parent().set_selected(false)

func _reset_all_money() -> void:
	for btn in money_buttons:
		if btn.get_parent().has_method("set_selected"):
			btn.get_parent().set_selected(false)

# ==================== ENVOI DE LA REQUÊTE ====================
func _on_create_lobby_pressed() -> void:
	# number_turn est déjà un int (-1 ou le nombre de tours)
	SoundManager.play_clique()
	var number_turn = selected_tours
	print(selected_money)
	print(selected_tours)
	Global.argent_depart = selected_money
	Global.number_turn = 999 if selected_tours == -1 else selected_tours
	Global.is_host = true
	
	var request_data = {
		"mainID": 2,
		"subID": 1,
		"clientID": Global.my_client_id,
		"data": {
			"mapID": selected_map_id,
			"numberTurn": number_turn,
			"moneyStart": selected_money,
			"username": Global.my_username,
		}
	}
	
	Reseau.send_data(request_data)
	
	

func _on_leave_pressed() -> void:
	SoundManager.play_clique_negatif()
	$".".hide()

# ==================== RÉCEPTION DU SIGNAL ====================
func _on_lobby_cree(match_id: int) -> void:
	Global.current_match_id = match_id
# On initialise la liste avec le créateur du lobby
	if Global.lobby_players.is_empty():
		Global.lobby_players = [{
			"clientID": Global.my_client_id,
			"username": Global.my_username
		}]
	
	var err = get_tree().change_scene_to_file("res://scenes/Menu/LobbyScreen.tscn")
	if err != OK:
		push_error("❌ Erreur changement de scène : " + str(err))
