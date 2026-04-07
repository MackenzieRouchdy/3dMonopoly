# CreateLobbyMenu.gd
extends Control

# Variables de sélection actuelles
var selected_tours: String = "Illimité"
var selected_money: int = 1500
var selected_map_id: int = 0   # Pour l'instant on met 0 (carte par défaut)

# Références aux boutons
@onready var tours_buttons: Array[Button] = [
	$MainPanel/Content/ToursSection/ToursContainer/IllimiteBtn,
	$MainPanel/Content/ToursSection/ToursContainer/Tours20,
	$MainPanel/Content/ToursSection/ToursContainer/Tours30,
	$MainPanel/Content/ToursSection/ToursContainer/Tours40,
	$MainPanel/Content/ToursSection/ToursContainer/Tours50
]

@onready var money_buttons: Array[Button] = [
	$MainPanel/Content/ArgentSection/ArgentContainer/Argent1000,
	$MainPanel/Content/ArgentSection/ArgentContainer/Argent1500,
	$MainPanel/Content/ArgentSection/ArgentContainer/Argent2000,
	$MainPanel/Content/ArgentSection/ArgentContainer/Argent3000
]

@onready var create_button: Button = $MainPanel/Content/CreateButton


func _ready() -> void:
	update_tours_selection("Illimité")
	update_money_selection(1500)
	if not Reseau.lobby_cree.is_connected(_on_lobby_cree):
		Reseau.lobby_cree.connect(_on_lobby_cree)



# ==================== MISE À JOUR VISUELLE ====================

func update_tours_selection(tours: String) -> void:
	selected_tours = tours
	for btn in tours_buttons:
		if (tours == "Illimité" and btn.name == "IllimiteBtn") or btn.text == tours:
			btn.modulate = Color(1.0, 0.84, 0.0)   # Jaune doré
		else:
			btn.modulate = Color(1.0, 1.0, 1.0)


func update_money_selection(amount: int) -> void:
	selected_money = amount
	for btn in money_buttons:
		if int(btn.text) == amount:
			btn.modulate = Color(1.0, 0.84, 0.0)
		else:
			btn.modulate = Color(1.0, 1.0, 1.0)


# ==================== ENVOI DE LA REQUÊTE AU SERVEUR ====================

func _on_create_lobby_pressed() -> void:
	# Conversion "Illimité" → -1 (convention courante)
	var number_turn = -1 if selected_tours == "Illimité" else int(selected_tours.split(" ")[0])
	Global.argent_depart = selected_money
	Global.number_turn = 999 if selected_tours == "Illimité" else int(selected_tours.split(" ")[0])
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
	
	# ==================== Traitement requete recu ====================
func _on_lobby_cree(match_id: int) -> void:
	Global.current_match_id = match_id
	var err = get_tree().change_scene_to_file("res://scenes/Menu/LobbyScreen.tscn")

# ==================== AUTRES FONCTIONS ====================


func _on_tours_button_pressed(tours: String) -> void:
	update_tours_selection(tours)


func _on_money_button_pressed(amount: int) -> void:
	update_money_selection(amount)


func _on_close_pressed() -> void:
	queue_free()
