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
	update_tours_selection(tours)

func _on_money_button_pressed(amount: int) -> void:
	update_money_selection(amount)

func _on_close_pressed() -> void:
	queue_free()

# ==================== MISE À JOUR VISUELLE (adapté aux entiers) ====================
func update_tours_selection(tours: int) -> void:
	selected_tours = tours
	
	for btn in tours_buttons:
		var is_selected = false
		
		if tours == -1 and btn.name == "ilimite_button":
			is_selected = true
		elif tours != -1 and btn.name.begins_with(str(tours) + "tours"):
			is_selected = true
		
		btn.modulate = Color(1.0, 0.84, 0.0) if is_selected else Color(1.0, 1.0, 1.0)

func update_money_selection(amount: int) -> void:
	selected_money = amount
	for btn in money_buttons:
		if btn.name.begins_with(str(amount)):
			btn.modulate = Color(1.0, 0.84, 0.0)
		else:
			btn.modulate = Color(1.0, 1.0, 1.0)
# ==================== ENVOI DE LA REQUÊTE ====================
func _on_create_lobby_pressed() -> void:
	# number_turn est déjà un int (-1 ou le nombre de tours)
	var number_turn = selected_tours
	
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
		}
	}
	
	Reseau.send_data(request_data)
	
	

# ==================== RÉCEPTION DU SIGNAL ====================
func _on_lobby_cree(match_id: int) -> void:
	Global.current_match_id = match_id
	var err = get_tree().change_scene_to_file("res://scenes/Menu/LobbyScreen.tscn")
	if err != OK:
		push_error("❌ Erreur changement de scène : " + str(err))
