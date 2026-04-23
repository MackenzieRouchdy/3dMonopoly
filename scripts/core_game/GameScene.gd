extends Node3D

#GameScene.gd

var my_turn : bool = false
var match_id : int = -1
var current_player_id : int = -1
var des_deja_lances : bool = false
var propriete_en_cours : int = -1

# --- [UI] A Remplacer par les vrais chemins 
# @onready var btn_des       = $%BtnLancerDes
# @onready var btn_acheter   = $%BtnAcheter
# @onready var btn_fin_tour  = $%BtnFinTour
# @onready var label_tour    = $%LabelTour
# @onready var label_des     = $%LabelDes
@onready var des_ui = $CanvasLayer/Control/DiceManager
@onready var popup_achat = $CanvasLayer/Control/BuyPropertyPopup
@onready var popup_chance = $CanvasLayer/Control/ChanceCardPopup
@onready var popup_community = $CanvasLayer/Control/CommunityCardPopup
@onready var popup_taxe_luxe = $CanvasLayer/Control/TaxeLuxe
@onready var popup_taxe_impot = $CanvasLayer/Control/TaxeImpot
@onready var popup_prison =  $CanvasLayer/Control/ActionsPrison

@onready var bouton_roll_dice = $CanvasLayer/Control/HUD/BottomPanel/Marge/BoutonsBasEcran/ROLLDICE
@onready var bouton_roll_dice_real = $CanvasLayer/Control/HUD/BottomPanel/Marge/BoutonsBasEcran/ROLLDICE/BoutonRollDice

@onready var bouton_roll_dice_prison = $CanvasLayer/Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/rolldice
@onready var bouton_roll_dice_prison_real = $CanvasLayer/Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/rolldice/TextureButton

@onready var bouton_pay_prison = $CanvasLayer/Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/pay
@onready var bouton_pay_prison_real = $CanvasLayer/Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/pay/TextureButton

@onready var bouton_card_prison = $CanvasLayer/Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/card
@onready var bouton_card_prison_real = $CanvasLayer/Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/card/TextureButton

@onready var label_tours_restants_prison =  $CanvasLayer/Control/ActionsPrison/MarginContainer/VBoxContainer/turns

@onready var label_money_p1 = $/root/Main/CanvasLayer/Control/HUD/LeftPanel/Margin/PlayersContainer/Player1/MarginContainer/ElementsPlayer/VBoxContainer/money
@onready var label_money_p2 = $/root/Main/CanvasLayer/Control/HUD/LeftPanel/Margin/PlayersContainer/Player2/MarginContainer/ElementsPlayer/VBoxContainer/money
@onready var label_money_p3 = $/root/Main/CanvasLayer/Control/HUD/LeftPanel/Margin/PlayersContainer/Player3/MarginContainer/ElementsPlayer/VBoxContainer/money
@onready var label_money_p4 = $/root/Main/CanvasLayer/Control/HUD/LeftPanel/Margin/PlayersContainer/Player4/MarginContainer/ElementsPlayer/VBoxContainer/money
var money_labels : Dictionary = {} # {client_id: label}

@onready var text_change_turn = $/root/Main/CanvasLayer/Control/HUD/Text_change_turn

@onready var end_turn_button =  $/root/Main/CanvasLayer/Control/HUD/BottomPanel/Marge/BoutonsBasEcran/ENDTURN
@onready var end_turn_button_real =  $/root/Main/CanvasLayer/Control/HUD/BottomPanel/Marge/BoutonsBasEcran/ENDTURN/BoutonEndTurn

@onready var player1_name = $/root/Main/CanvasLayer/Control/HUD/LeftPanel/Margin/PlayersContainer/Player1/MarginContainer/ElementsPlayer/VBoxContainer/pseudo
@onready var player2_name = $/root/Main/CanvasLayer/Control/HUD/LeftPanel/Margin/PlayersContainer/Player2/MarginContainer/ElementsPlayer/VBoxContainer/pseudo
@onready var player3_name = $/root/Main/CanvasLayer/Control/HUD/LeftPanel/Margin/PlayersContainer/Player3/MarginContainer/ElementsPlayer/VBoxContainer/pseudo
@onready var player4_name = $/root/Main/CanvasLayer/Control/HUD/LeftPanel/Margin/PlayersContainer/Player4/MarginContainer/ElementsPlayer/VBoxContainer/pseudo
var _slot_labels : Array



@onready var board = $SandboxBoard

func _ready():
	# On attend une frame pour que l'éditeur finisse de calculer la taille
	await get_tree().process_frame
	#Connexion des signaux réseau
	Reseau.snapshot_recu.connect(_on_snapshot_recu)
	Reseau.tour_change.connect(_on_tour_change)
	Reseau.des_lances.connect(_on_des_lances)
	Reseau.propriete_achetee.connect(_on_propriete_achetee)
	Reseau.maison_construite.connect(_on_maison_construite)
	#Reseau.hotel_construit.connect(_on_hotel_construit)
	Reseau.sorti_de_prison.connect(_on_sorti_de_prison)
	Reseau.joueur_en_faillite.connect(_on_joueur_en_faillite)
	Reseau.jeu_termine.connect(_on_jeu_termine)
	Reseau.jeu_demarre.connect(_on_jeu_demarre)
	#Reseau.partie_demarree.connect(_on_jeu_demarre)
	Reseau.fin_tour.connect(_on_end_turn)

	#connexion signaux affichage
	popup_achat.achat_confirme.connect(_on_buy_button_clicked)
	
	bouton_roll_dice_real.pressed.connect(action_lancer_des.bind())
	end_turn_button_real.pressed.connect(action_fin_tour.bind())
	
	bouton_roll_dice_prison_real.pressed.connect(action_lancer_des.bind())
	bouton_pay_prison_real.pressed.connect(action_get_out_of_jail.bind())
	bouton_card_prison_real.pressed.connect(func(): 
		action_use_a_card(Global.cartes_prison.get(Global.my_client_id, -1)))
	
	_slot_labels = [player1_name, player2_name, player3_name, player4_name]
	for i in Global.lobby_players.size():
		_slot_labels[i].text = Global.lobby_players[i]["username"]
	_update_ui()
	Reseau.send_data({
		"mainID": 2,
		"subID": 5,
		"clientID": Global.my_client_id,
			"data": {
			"matchID": Global.current_match_id
		}
	}
	)
	_on_jeu_demarre()
	
	
	#fcts de test
	
	##Dés
	#var btn = Button.new()
	#btn.text = "Test Dés"
	#btn.position = Vector2(50, 50)
	#btn.size = Vector2(150, 50)     
	#btn.focus_mode = Control.FOCUS_NONE
	#btn.pressed.connect(func():
		#var fake_data = {
			#"clientId": 1,
			#"dice1": randi_range(1, 6),
			#"dice2": randi_range(1, 6)
		#}
		#_on_des_lances(fake_data)
		#)
	#btn.focus_mode = Control.FOCUS_NONE
	#$CanvasLayer/Control.add_child(btn)
	#
	##Achat propriété
	#var btn_achat = Button.new()
	#btn_achat.text = "Test Achat"
	#btn_achat.position = Vector2(50, 120)
	#btn_achat.size = Vector2(150, 50)
	#btn_achat.focus_mode = Control.FOCUS_NONE
	#btn_achat.pressed.connect(func():
		#my_turn = true  # forcer mon tour
		#var fake_data = {"clientID": 1, "dice1": 0, "dice2": 0, "card": 200}
		## changer deuxième chiffre pour simuler une autre case
		#_appliquer_effet_case(1, 1, fake_data)
	#)
	#$CanvasLayer/Control.add_child(btn_achat)
	#
	##carte chance / commu
	#var btn_carte = Button.new()
	#btn_carte.text = "Test Carte"
	#btn_carte.position = Vector2(50, 190)
	#btn_carte.size = Vector2(150, 50)
	#btn_carte.focus_mode = Control.FOCUS_NONE
	#btn_carte.pressed.connect(func():
		#var fake_data = {"clientID": 1, "dice1": 0, "dice2": 0, "card": 100}
		#_appliquer_carte(1, 102)
	#)
	#$CanvasLayer/Control.add_child(btn_carte)
func _on_jeu_demarre() -> void:
	match_id = Global.current_match_id
	Global.positions_joueurs.clear()
	money_labels.clear()
	Global.maisons_proprietes.clear()

	var labels = [label_money_p1, label_money_p2, label_money_p3, label_money_p4]
	for i in range(Global.lobby_players.size()):
		var client_id = int(Global.lobby_players[i].get("clientID", -1))
		if client_id == -1:
			continue
		Global.positions_joueurs[client_id] = 0
		if i < labels.size():
			money_labels[client_id] = labels[i]

	print("money_labels : ", money_labels.keys())
	print("lobby_players : ", Global.lobby_players)
	_update_ui()
	
func get_username(client_id: int) -> String:
	for player in Global.lobby_players:
		if player.get("clientID") == client_id:
			return player.get("username", "Joueur inconnu")
	return "Joueur " + str(client_id)  # fallback si pas trouvé

func _on_tour_change(new_current_client_id: int) -> void:
	current_player_id = new_current_client_id
	my_turn = (current_player_id == Global.my_client_id)

	var username = get_username(new_current_client_id)

	if my_turn:
		print("C'est mon tour !")
		text_change_turn.text = "C'est ton tour !"
	else:
		print("Tour du joueur : ", username)
		text_change_turn.text = "Tour de " + username

	text_change_turn.show()
	

	await get_tree().create_timer(2.0).timeout
	des_deja_lances = false
	text_change_turn.hide()
	_update_ui()
	
func _update_ui():
	#a update quand on aura la scène
	#ex griser le bouton lancer les dés, permettre ou non l'affichage du bouton acheter etc
	end_turn_button.hide()
	if my_turn:
		if is_in_prison(current_player_id):
			_update_prison_ui()
			popup_prison.show()
		elif not des_deja_lances:
			bouton_roll_dice.show()
	else :
		bouton_roll_dice.hide()
		end_turn_button.hide()
		
func _update_prison_ui():
	var tours = get_tours_prison(Global.my_client_id)
	var a_carte = Global.cartes_prison.get(Global.my_client_id,0) > 0
	var dernier_tour = (tours <= 1)
	
	label_tours_restants_prison.text = "Tours restants : " + str(tours) 
	
	if not dernier_tour:
		bouton_roll_dice_prison.show()
		if a_carte:
			bouton_card_prison.show()
		else:
			bouton_card_prison.hide()
	else:
		bouton_roll_dice_prison.hide()
		bouton_card_prison.hide()
		
func is_in_prison(client_id: int) -> bool:
	var etat = Global.etat_prison.get(client_id,{})
	return etat.get("in_prison",false)
	
func get_tours_prison(client_id: int) -> int:
	var etat = Global.etat_prison.get(client_id,{})
	return etat.get("tours_restants",0)
	
func _on_end_turn(client_id: int):
	print("Joueur %d a terminé son tour, envoi ready..." % client_id)
	action_ready_next_turn()


func get_rent(proprety_id: int, nb_maisons: int, nb_stations_owner:int, dice_total: int) -> int:
	var case_data = GameData.PROPERTIES.get(proprety_id,null)
	if case_data == null:
		return 0
	
	match case_data.get("type", ""):
		"property":
			match nb_maisons:
				0: return case_data.get("rent_base",0)
				1: return case_data.get("rent_1h",0)
				2: return case_data.get("rent_2h",0)
				3: return case_data.get("rent_3h",0)
				4: return case_data.get("rent_4h",0)
				5: return case_data.get("rent_hotel",0)
		"station":
			match nb_stations_owner:
				1: return case_data.get("rent_base", 25)
				2: return case_data.get("rent_1station", 50)
				3: return case_data.get("rent_2station", 100)
				_: return case_data.get("rent_3station", 200)
		"utility":
			return case_data.get("rent_multiplier",10) * dice_total
	return 0
	
#ACTIONS JOUEUR
#Faudra brancher les boutons de la scène aux fonctions

func update_money(client_id: int, delta: int) -> void:
	print("DEBUG MONEY: Joueur ", client_id, " reçoit ", delta, " (Raison: ", get_stack(), ")")
	var id: int  = int(client_id)
	var amount: int = int(delta)
	if money_labels.has(id):
		UiAnimationManager.animate_label(money_labels[id], delta)
	else:
		print("ERREUR : client_id %d pas trouvé dans money_labels" % client_id)

func action_lancer_des():
	popup_prison.hide()
	if not my_turn or des_deja_lances:
		return
		
	bouton_roll_dice.hide()
	
	Reseau.send_data({
		"mainID" : 3, 
		"subID" : 1,
		"clientID": Global.my_client_id,
		"data" : {
			"matchID": Global.current_match_id}
	})

	
func action_get_out_of_jail(): #payer 50 pour sortir de la prison
	if not my_turn:
		return
	popup_prison.hide()
	Reseau.send_data({
		"mainID":3,
		"subID" : 2,
		"clientID": Global.my_client_id,
		"data" : {
			"matchID": Global.current_match_id
			}
	})
	

func action_use_a_card(cardID: int):
	if not my_turn:
		return
	popup_prison.hide()
	Reseau.send_data({
		"mainID":3,
		"subID" :3,
		"clientID": Global.my_client_id,
		"data" : {
			"matchID": Global.current_match_id,
			"cardID": cardID
		}
	})
	
func _on_buy_button_clicked():
	if propriete_en_cours!=-1:
		action_acheter_propriete(propriete_en_cours)
		propriete_en_cours=-1
	
func action_acheter_propriete(property_id: int):
	if not my_turn:
		return
	Reseau.send_data({
		"mainID": 3,
		"subID": 4,
		"clientID": Global.my_client_id,
		"data": {
			"matchID": Global.current_match_id,
			"propertyID": property_id
		}
	})
		
func action_construire_maison(property_id: int, totalHouses: int):
	if not my_turn:
		return
	Reseau.send_data({
		"mainID": 3,
		"subID": 5,
		"clientID": Global.my_client_id,
		"data": {
			"matchID": Global.current_match_id,
			"propertyID": property_id,
			"totalHouses": totalHouses
			}
		})
		
func action_fin_tour():
	if not my_turn or not des_deja_lances:
		return
		
	end_turn_button.hide()
	Reseau.send_data({
		"mainID": 3,
		"subID": 6,
		"clientID": Global.my_client_id,
		"data": {
			"matchID": Global.current_match_id
		}
	})

func action_ready_next_turn():
	Reseau.send_data({
		"mainID": 3,
		"subID": 7,
		"clientID": Global.my_client_id,
		"data": {
			"matchID": Global.current_match_id
		}
	})
	

#Handlers
	

func _on_des_lances(data: Dictionary):
	des_deja_lances = true
	
	#sécurtié ui
	bouton_roll_dice.hide()
	end_turn_button.hide()
	
	#var client_id: int = data.get("clientID", -1)
	var d1: int = data.get("dice1", 0)
	var d2: int = data.get("dice2", 0)
	var total := d1 + d2
	if d1==d2:
		des_deja_lances= false
	
	#animation des dés, popup 
	des_ui.show()
	await des_ui.run_dice_animation(d1, d2)
	
	if is_in_prison(current_player_id):
		if d1!=d2: #pas de double, reste en prison
			var tours_restants = get_tours_prison(current_player_id) -1
			if tours_restants <= 0:
				#dernier tour - sortie forcée avec paiement
				update_money(current_player_id, -50)
				Global.etat_prison.erase(current_player_id)
				print("Joueur %d sort de prison après 3 tours (paiement auto)" % current_player_id)
			else: #maj les tours restants
				Global.etat_prison[current_player_id]["tours_restants"] = tours_restants
				des_deja_lances = true
				if my_turn:
					end_turn_button.show()
				return #pas de déplacements
		else:
			#Double - sortie gratuite
			Global.etat_prison.erase(current_player_id)
			print("Joueur %d sort de prison par double" % current_player_id)
			#continue un déplacement
			
	#Deplacement si sorti de prison ou normal
	var ancienne_pos : int = Global.positions_joueurs.get(current_player_id, 0)
	var nouvelle_pos : int = (ancienne_pos+total) % 40
	
	var passe_par_depart: bool = (ancienne_pos + total) >= 40 and nouvelle_pos != 0
	
	Global.positions_joueurs[current_player_id] = nouvelle_pos
	

	
	print("positions actuelles : ", Global.positions_joueurs)
	print("client_id=%d  ancienne=%d  nouvelle=%d" % [current_player_id, ancienne_pos, nouvelle_pos])
	await board.move_pion(current_player_id, ancienne_pos, nouvelle_pos)
	await get_tree().create_timer(1.0).timeout
	if passe_par_depart:
		update_money(current_player_id,200)
	
	_appliquer_effet_case(current_player_id, nouvelle_pos , data)
	
func _appliquer_effet_case(client_id: int, position : int, data : Dictionary):
	var case_data = GameData.PROPERTIES.get(position, null)
	if case_data == null:
		return
	
	match case_data.get("type",""): #on fetch le type de la case pour le match
		"property", "station" , "utility":
			var proprietaire = Global.proprietes_joueurs.get(position,-1)
			if proprietaire == -1: 
				#personne ne possède la propriété, on met le popup
				if my_turn:
					_afficher_popup_achat(position, case_data)
				await get_tree().create_timer(2.0).timeout
			elif proprietaire != client_id:
				# Calcul loyer
				var nb_maisons = Global.maisons_proprietes.get(position,0)
				var d1 = data.get("dice1",0)
				var d2 = data.get("dice2",0)
				
				# Compter les stations du propriétaire si c'est une station
				var nb_stations = 0
				if case_data.get("type") == "station":
					for prop_id in Global.proprietes_joueurs:
						if Global.proprietes_joueurs[prop_id] == proprietaire:
							if GameData.PROPERTIES.get(prop_id, {}).get("type") == "station":
								nb_stations+=1
								
				var loyer = get_rent(position,nb_maisons,nb_stations,d1+d2)
				update_money(current_player_id, - loyer)
				update_money(proprietaire,loyer)
				#[UI] Maybe afficher un popup pour le loyer
			else: 
				print("DEBUG : Ta propriété, rien") 
		"tax":
			_afficher_popup_tax(client_id, case_data.effect)
			await get_tree().create_timer(2.0).timeout
		"card_chance","card_community":
			var card_id = data.get("card",-1)
			_appliquer_carte(client_id, card_id)
		"special":
			_appliquer_effet_special(client_id, case_data)
			await get_tree().create_timer(2.0).timeout
	if my_turn:
		if des_deja_lances:
			end_turn_button.show()
		else:
			bouton_roll_dice.show()

func _afficher_popup_achat(position : int, case_data: Dictionary):
	propriete_en_cours=position
	popup_achat.show_property(position)
	popup_achat.show()
	
	
#fonction associée à un bouton, à voir si on la met ou si on reste sur le principe des popup qui s'auto clear
func _clear_all_popups():
	popup_achat.hide()
	popup_chance.hide()
	popup_community.hide()
	popup_taxe_impot.hide()
	popup_taxe_luxe.hide()
	
func _afficher_popup_tax(client_id: int, pop_up :String):
	
	if pop_up == "income_tax":
		if my_turn:
			popup_taxe_impot.show()
			await get_tree().create_timer(3.0).timeout
			popup_taxe_impot.hide()
		update_money(client_id,-GameData.PROPERTIES[4].price)
		
	elif pop_up == "luxury_tax":
		if my_turn:
			popup_taxe_luxe.show()
			await get_tree().create_timer(3.0).timeout
		popup_taxe_luxe.hide()
		update_money(client_id,-GameData.PROPERTIES[38].price)
		
	else:
		print("Débug, erreur taxe non reconnue")
	print("joueur %d paie une taxe" % client_id)

	
func _appliquer_carte(client_id: int, card_id:int):
	var card : Dictionary
	if card_id >= 100 and card_id < 200:
		card = GameData.CHANCE_CARDS.get(card_id,{})
		popup_chance.show()
		popup_chance.show_card(card_id)
	else:
		card = GameData.COMMUNITY_CHEST_CARDS.get(card_id,{})
		popup_community.show()
		popup_community.show_card(card_id)
		
	if card.is_empty():
		print("carte inconnue id: " ,card_id)
		return
		
	await get_tree().create_timer(2.0).timeout
	# Appliquer l'effet
	match card.get("effect", ""):
		"receive_money":        
			# Serveur gère le virement, on affiche juste
			print("Joueur %d reçoit %d" % [client_id, card["amount"]])
			update_money(client_id, card["amount"])
			
		"pay_money":
			print("Joueur %d paie %d" % [client_id, abs(card["amount"])])
			update_money(client_id, card["amount"])
		
		"move_to_start":
			update_money(client_id, 200)
			board.move_pion(client_id,Global.positions_joueurs.get(client_id, 0),0)
			Global.positions_joueurs[client_id] = 0
			
		"go_to_jail":
			Global.etat_prison[client_id] = {"in_prison":true, "tours_restants":3}
			Global.positions_joueurs[client_id] = 10
			await board.play_prison_animation(client_id)
			print("Joueur %d envoyé en prison !" % client_id)
			
			des_deja_lances=true
			end_turn_button.show()
			
		"get_out_jail_free":
			Global.cartes_prison[client_id] = 1
			print("Joueur %d a une carte sortie de prison" % client_id)
	
func _appliquer_effet_special(client_id: int, case_data: Dictionary):
	match case_data.get("effect", ""):
		"collect_start":
			update_money(client_id, 200)
			board.move_pion(client_id,Global.positions_joueurs.get(client_id, 0),0)
			Global.positions_joueurs[client_id] = 0
		"visit_jail":
			pass  # rien
		"free_parking":
			pass  # rien
		"go_to_jail":
			Global.etat_prison[client_id] = {"in_prison":true, "tours_restants":3}
			Global.positions_joueurs[client_id] = 10
			await board.play_prison_animation(client_id)
			print("Joueur %d envoyé en prison !" % client_id)
			
			des_deja_lances=true
			end_turn_button.show()

func _on_propriete_achetee(client_id: int, property_id: int):
	print("Joueur %d a acheté la propriété %d" % [client_id, property_id])
	Global.proprietes_joueurs[property_id] = client_id
	board.highlight_property(property_id,client_id)
	var case_data = GameData.PROPERTIES.get(property_id)
	if case_data and case_data.has("price"):
		var prix = case_data["price"]
		update_money(client_id, -prix)
	
func _on_maison_construite(data: Dictionary):
	print("Maison construite : ", data)
	var prop_id = data.get("propertyID", -1)
	var total = data.get("totalHouses",0)
	if prop_id != -1:
		Global.maisons_proprietes[prop_id] = total
	if Global.maisons_proprietes[prop_id] >4:
		board.place_buildings(prop_id,total,true,current_player_id)
	else :
		board.place_buildings(prop_id,total,false,current_player_id)
	
func _on_sorti_de_prison(client_id: int):
	print("Joueur %d est sorti de prison" % client_id)
	Global.etat_prison.erase(client_id)
	popup_prison.hide()
	if my_turn:
		bouton_roll_dice.show()

	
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
