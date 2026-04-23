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
	"taxe_luxe": $Control/TaxeLuxe
}

# Références aux conteneurs de boutons
@onready var btn_containers = {
	"roll": $Control/HUD/BottomPanel/Marge/BoutonsBasEcran/ROLLDICE,
	"end": $Control/HUD/BottomPanel/Marge/BoutonsBasEcran/ENDTURN,
	"jail_roll": $Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/rolldice,
	"jail_pay": $Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/pay,
	"jail_card": $Control/ActionsPrison/MarginContainer/VBoxContainer/VBoxContainer/card
}

@onready var label_turn = $Control/HUD/Text_change_turn
@onready var dice_ui = $Control/DiceManager
@onready var prison_turns_label = $Control/ActionsPrison/MarginContainer/VBoxContainer/turns

var money_labels : Dictionary = {}

func _ready():
	# 1. Connexion des boutons du HUD et de la Prison
	btn_containers.roll.get_node("BoutonRollDice").pressed.connect(func(): roll_dice_pressed.emit())
	btn_containers.end.get_node("BoutonEndTurn").pressed.connect(func(): end_turn_pressed.emit())
	btn_containers.jail_roll.get_node("TextureButton").pressed.connect(func(): roll_dice_pressed.emit())
	btn_containers.jail_pay.get_node("TextureButton").pressed.connect(func(): jail_pay_pressed.emit())
	btn_containers.jail_card.get_node("TextureButton").pressed.connect(func(): jail_card_pressed.emit())
	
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

func update_money(client_id: int, delta: int):
	var id_key = int(client_id)
	if money_labels.has(id_key):
		UiAnimationManager.animate_label(money_labels[id_key], delta)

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
