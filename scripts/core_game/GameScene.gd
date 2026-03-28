extends Node3D

#GameScene.gd

var my_turn : bool = false
var match_id : int = -1
var current_player_id : int = -1
var des_deja_lances : bool = false

# --- [UI] A Remplacer par les vrais chemins 
# @onready var btn_des       = $%BtnLancerDes
# @onready var btn_acheter   = $%BtnAcheter
# @onready var btn_fin_tour  = $%BtnFinTour
# @onready var label_tour    = $%LabelTour
# @onready var label_des     = $%LabelDes
@onready var des_ui = $CanvasLayer/Control/DiceManager

func _ready():
	
	#Connexion des signaux réseau
	Reseau.snapshot_recu.connect(_on_snapshot_recu)
	Reseau.tour_change.connect(_on_tour_change)
	Reseau.des_lances.connect(_on_des_lances)
	Reseau.propriete_achetee.connect(_on_propriete_achetee)
	Reseau.maison_construite.connect(_on_maison_construite)
	Reseau.hotel_construit.connect(_on_hotel_construit)
	Reseau.sorti_de_prison.connect(_on_sorti_de_prison)
	Reseau.joueur_en_faillite.connect(_on_joueur_en_faillite)
	Reseau.jeu_termine.connect(_on_jeu_termine)
	
	#fcts de test
	var btn = Button.new()
	btn.text = "Test Dés"
	btn.position = Vector2(50, 50)
	btn.size = Vector2(150, 50)     
	btn.focus_mode = Control.FOCUS_NONE
	btn.pressed.connect(func():
		var fake_data = {
			"clientId": 1,
			"dice1": randi_range(1, 6),
			"dice2": randi_range(1, 6)
		}
		_on_des_lances(fake_data)
		)
	btn.focus_mode = Control.FOCUS_NONE
	$CanvasLayer/Control.add_child(btn)
	
	

	
func _on_tour_change(new_current_client_id: int):
	current_player_id = new_current_client_id
	my_turn = (current_player_id == Global.my_client_id)
	des_deja_lances = false
	
	#Débug, à changer quand on a la scène
	if my_turn:
		print("C'est mon tour")
	else:
		print("Tour du joueur: ", current_player_id)
	
	_update_ui()
	
func _update_ui():
	#a update quand on aura la scène
	#ex griser le bouton lancer les dés, permettre ou non l'affichage du bouton acheter etc
	pass
	
#ACTIONS JOUEUR
#Faudra brancher les boutons de la scène aux fonctions

func action_lancer_des():
	if not my_turn or des_deja_lances:
		return
	Reseau.send_data({
		"MainID" : 3, "SubID" : 1,
		"data" : {"clientID": Global.my_client_id, "MatchID": match_id}
	})
	
func action_acheter_propriete(property_id: int):
	if not my_turn:
		return
	Reseau.send_data({
		"mainID": 3, "subID": 2,
		"data": {
			"clientID": Global.my_client_id,
			"MatchID": match_id,
			"propertyID": property_id
			}
		})

func action_fin_tour():
	if not my_turn or not des_deja_lances:
		return
	Reseau.send_data({
		"mainID": 3, "subID": 3,
		"data": {"clientID": Global.my_client_id, "MatchID": match_id}
		})
		
#Handlers
	




func _on_des_lances(data: Dictionary):
	des_deja_lances = true
	
	var client_id: int = data.get("clientId", -1)
	var d1: int = data.get("dice1", 0)
	var d2: int = data.get("dice2", 0)
	var total := d1 + d2
	
	#animation des dés, popup 
	des_ui.show()
	await des_ui.run_dice_animation(d1, d2)

	var ancienne_pos : int = Global.positions_joueurs.get(client_id, 0)
	var nouvelle_pos : int = (ancienne_pos+total) % 40
	Global.positions_joueurs[client_id] = nouvelle_pos
	
	_appliquer_effet_case(client_id, nouvelle_pos , data)
	
	_update_ui()
	
func _appliquer_effet_case(client_id: int, position : int, data : Dictionary):
	#A implémenter quand on sera vraiment sur de la structure des cases coté client
	pass

func _on_propriete_achetee(client_id: int, property_id: int):
	print("Joueur %d a acheté la propriété %d" % [client_id, property_id])
	# [UI] Mettre à jour la couleur de la case sur le plateau
	
func _on_maison_construite(data: Dictionary):
	print("Maison construite : ", data)
	# [UI] Afficher une maison sur la case data["propertyID"]
	
func _on_hotel_construit(data: Dictionary):
	print("Hôtel construit : ", data)
	# [UI] Remplacer les maisons par un hôtel sur data["propertyID"]
	
func _on_sorti_de_prison(client_id: int):
	print("Joueur %d est sorti de prison" % client_id)
	# [UI] Déplacer le pion hors de la case Prison
	
func _on_joueur_en_faillite(client_id: int):
	print("Joueur %d est en faillite !" % client_id)
	# [UI] Griser le pion / retirer le joueur de l'interface
	
func _on_jeu_termine(winner_id: int):
	print("Partie terminée ! Gagnant : ", winner_id)
	# [UI] Afficher l'écran de victoire
	
func _on_snapshot_recu(state: Dictionary):
	# Appelé à la reconnexion ou au démarrage — reconstruit tout l'état
	print("Snapshot reçu, reconstruction de l'état...")
	# [UI] Parcourir state et repositionner tous les pions, propriétés, argent, etc.
