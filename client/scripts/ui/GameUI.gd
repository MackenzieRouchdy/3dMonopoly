# GameUI.gd
extends CanvasLayer

signal roll_dice_pressed
signal end_turn_pressed
signal buy_decision_received(accepted: bool)
signal jail_pay_pressed
signal jail_card_pressed
signal popup_finished
# Références aux popups
@onready var popups = {
	"achat": $Control/BuyPropertyPopup,
	"prison": $Control/ActionsPrison,
	"chance": $Control/ChanceCardPopup,
	"community": $Control/CommunityCardPopup,
	"taxe_impot": $Control/TaxeImpot,
	"taxe_luxe": $Control/TaxeLuxe,
	"achat_maison" : $Control/AchatMaison
}

# Références aux conteneurs de boutons
@onready var btn_containers = {
	"roll": $Control/HUD/BottomPanel/Marge/BoutonsBasEcran/ROLLDICE,
	"end": $Control/HUD/BottomPanel/Marge/BoutonsBasEcran/ENDTURN,
	"jail_roll": $Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/rolldice,
	"jail_pay": $Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/pay,
	"jail_card": $Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/card,
	"maison_up" : $Control/AchatMaison/MarginContainer/VBoxContainer/HouseSelector/PlusControl/Plus,
	"maison_down" :  $Control/AchatMaison/MarginContainer/VBoxContainer/HouseSelector/MinusControl/Minus,
	"maison_buy" : $Control/AchatMaison/MarginContainer/VBoxContainer/VBoxContainer/AcheterControl/Acheter,
	"maison_pass" :  $Control/AchatMaison/MarginContainer/VBoxContainer/VBoxContainer/PasserControl/Button
	
}



@onready var label_turn = $Control/HUD/Text_change_turn
@onready var dice_ui = $Control/DiceManager
@onready var prison_turns_label = $Control/ActionsPrison/MarginContainer/VBoxContainer/turns

@onready var label_nom_maison = $Control/AchatMaison/MarginContainer/VBoxContainer/Header/Nom
@onready var nb_maisons_current = $Control/AchatMaison/MarginContainer/VBoxContainer/Owner/owner
@onready var nb_maisons_to_buy = $Control/AchatMaison/MarginContainer/VBoxContainer/HouseSelector/HouseNumber/Label
@onready var prix_maisons_to_buy = $Control/AchatMaison/MarginContainer/VBoxContainer/PriceBlock/BuyPrice
var money_labels : Dictionary = {}

func _ready():
	# 1. Connexion des boutons du HUD et de la Prison
	btn_containers.roll.get_node("BoutonRollDice").pressed.connect(func(): roll_dice_pressed.emit())
	btn_containers.end.get_node("BoutonEndTurn").pressed.connect(func(): end_turn_pressed.emit())
	btn_containers.jail_roll.get_node("TextureButton").pressed.connect(func(): roll_dice_pressed.emit())
	btn_containers.jail_pay.get_node("TextureButton").pressed.connect(func(): jail_pay_pressed.emit())
	btn_containers.jail_card.get_node("TextureButton").pressed.connect(func(): jail_card_pressed.emit())
	btn_containers.maison_up.pressed.connect(_on_maison_up)
	btn_containers.maison_down.pressed.connect(_on_maison_down)
	btn_containers.maison_buy.pressed.connect(_on_maison_buy)
	btn_containers.maison_pass.pressed.connect(func(): popups.achat_maison.hide())
	
	# 2. Connexion du popup d'achat (achat.gd)
	# On branche uniquement le signal 'choice_made' qui existe dans ton script
	popups.achat.choice_made.connect(_on_buy_choice_received)

# Fonction de relais pour la GameScene
func _on_buy_choice_received(accepted: bool):
	buy_decision_received.emit(accepted)

# --- RESTE DU CODE (SANS CHANGEMENT) ---

func setup_money_labels(players: Array, labels: Array):
	money_labels.clear()
	for i in range(players.size()):
		var raw_id = players[i].get("clientID", -1)
		var id = int(raw_id)
		if id != -1 and i < labels.size():
			money_labels[id] = labels[i]
			

var _is_updating_money : bool = false # Le verrou
func update_money(client_id: int, delta: int):
	# TANT QU'UNE MISE À JOUR EST EN COURS, ON ATTEND
	while _is_updating_money:
		await get_tree().process_frame
	
	# ON VERROUILLE
	_is_updating_money = true
	
	print("UPDATE MONEY: Joueur ", client_id, " change de ", delta)
	var id_key = int(client_id)
	
	if money_labels.has(id_key):
		# IMPORTANT : On ajoute "await" ici pour attendre que l'animation se termine
		await UiAnimationManager.animate_label(money_labels[id_key], delta)
	
	# ON LIBÈRE LE VERROU
	_is_updating_money = false

func update_prison_ui(tours: int, has_card: bool):
	prison_turns_label.text = "Tours restants : " + str(tours)
	btn_containers.jail_roll.visible = (tours > 1)
	btn_containers.jail_card.visible = has_card and (tours > 1)
	popups.prison.show()

func text_tour_change(text: String):
	label_turn.text = text
	label_turn.show()
	await get_tree().create_timer(2.0).timeout
	label_turn.hide()

func set_controls(can_roll: bool, can_end: bool):
	btn_containers.roll.visible = can_roll
	btn_containers.end.visible = can_end

func show_popup(type: String, data = null):
	if not popups.has(type):
		return
		
	if type == "achat":
		popups.achat.show_property(data)
	elif type  == "chance":
		popups[type].show_card(data)
	elif type == "community":
		SoundManager.play_coffre()
		popups[type].show_card(data)
		
	
	popups[type].show()

	# LOGIQUE AUTO-HIDE :
	# Si c'est une taxe ou une carte, on attend 4s puis on cache
	if type != "achat" and type != "prison":
		await get_tree().create_timer(4.0).timeout
		popups[type].hide()
		popup_finished.emit() # On prévient que le temps est écoulé

func hide_all_popups():
	for p in popups.values():
		p.hide()
		
var _maison_property_id: int = -1
var _maison_compteur: int = 0
var _maisons_actuelles: int = 0
var _current_prop_house_price = 0


	


func show_popup_maison(prop_id: int):
	_maison_property_id = prop_id
	_maisons_actuelles = Global.maisons_proprietes.get(prop_id, 0)
	_maison_compteur = 0
	var prop = GameData.PROPERTIES.get(prop_id, {})
	label_nom_maison.text = prop.get("name", "???")
	_current_prop_house_price = prop.get("house_cost",0)
	_refresh_maison_ui()
	popups.achat_maison.show()

func _refresh_maison_ui():
	nb_maisons_current.text = str(_maisons_actuelles) + " → " + str(_maisons_actuelles + _maison_compteur)
	nb_maisons_to_buy.text= str(_maison_compteur)
	prix_maisons_to_buy.text = "Prix à Payer :" + str(_maison_compteur*_current_prop_house_price) +"M" 
	btn_containers.maison_up.disabled = (_maisons_actuelles + _maison_compteur >= 5)
	btn_containers.maison_down.disabled = (_maison_compteur <= 0)
	btn_containers.maison_buy.disabled = (_maison_compteur <= 0)

func _on_maison_up():
	if _maisons_actuelles + _maison_compteur < 5:
		_maison_compteur += 1
		_refresh_maison_ui()

func _on_maison_down():
	if _maison_compteur > 0:
		_maison_compteur -= 1
		_refresh_maison_ui()

func _on_maison_buy():
	if _maison_compteur <= 0:
		return

	ReseauManager.build_house(_maison_property_id, _maison_compteur+_maisons_actuelles)
	popups.achat_maison.hide()
