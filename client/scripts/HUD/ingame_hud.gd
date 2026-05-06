extends Control

# --- Chargement des icônes ---
const ICON_CLASSE_1 = preload("res://design_raw/ui_ux/voleur_classe.png")
const ICON_CLASSE_2 = preload("res://design_raw/ui_ux/double_classe.png")
const ICON_CLASSE_3 = preload("res://design_raw/ui_ux/case_depart_classe.png")

const PLAYER_COLORS : Array = [
	Color(0.9, 0.15, 0.15, 1), # Rouge
	Color(0.15, 0.35, 0.9,  1), # Bleu
	Color(0.15, 0.75, 0.25, 1), # Vert
	Color(0.95, 0.80, 0.10, 1), # Jaune
]

# --- Références UI ---
@onready var player1_name = $LeftPanel/Margin/PlayersContainer/Player1/MarginContainer/ElementsPlayer/VBoxContainer/P1_Name
@onready var player2_name = $LeftPanel/Margin/PlayersContainer/Player2/MarginContainer/ElementsPlayer/VBoxContainer/P2_Name
@onready var player3_name = $LeftPanel/Margin/PlayersContainer/Player3/MarginContainer/ElementsPlayer/VBoxContainer/P3_Name
@onready var player4_name = $LeftPanel/Margin/PlayersContainer/Player4/MarginContainer/ElementsPlayer/VBoxContainer/P4_Name

@onready var player1_avatar = $LeftPanel/Margin/PlayersContainer/Player1/MarginContainer/ElementsPlayer/Avatar
@onready var player2_avatar = $LeftPanel/Margin/PlayersContainer/Player2/MarginContainer/ElementsPlayer/Avatar
@onready var player3_avatar = $LeftPanel/Margin/PlayersContainer/Player3/MarginContainer/ElementsPlayer/Avatar
@onready var player4_avatar = $LeftPanel/Margin/PlayersContainer/Player4/MarginContainer/ElementsPlayer/Avatar

@onready var player1_background = $LeftPanel/Margin/PlayersContainer/Player1/ColorBackground
@onready var player2_background = $LeftPanel/Margin/PlayersContainer/Player2/ColorBackground
@onready var player3_background = $LeftPanel/Margin/PlayersContainer/Player3/ColorBackground
@onready var player4_background = $LeftPanel/Margin/PlayersContainer/Player4/ColorBackground

# Listes pour l'itération
var _slot_labels : Array
var _slot_avatars : Array
var _slot_backgrounds : Array

func _ready() -> void:
	_slot_labels = [player1_name, player2_name, player3_name, player4_name]
	_slot_avatars = [player1_avatar, player2_avatar, player3_avatar, player4_avatar]
	_slot_backgrounds = [player1_background, player2_background, player3_background, player4_background]
	
	# On commence par tout cacher (au cas où il y a moins de 4 joueurs)
	for slot in _slot_backgrounds:
		slot.get_parent().hide()

	# Initialisation des joueurs présents
	for i in range(Global.lobby_players.size()):
		var player_data = Global.lobby_players[i]
		var c_id = int(player_data["clientID"])
		
		# Afficher le slot
		_slot_backgrounds[i].get_parent().show()
		
		# 1. Texte du pseudo
		_slot_labels[i].text = player_data["username"]
		
		# 2. Couleur du Background
		_slot_backgrounds[i].color = _get_player_color(c_id)
		
		# 3. Configuration et attribution de l'Avatar
		var avatar_node = _slot_avatars[i]
		_setup_avatar_rect(avatar_node)
		_assign_avatar_texture(avatar_node, c_id)

# --- Fonctions Utilitaires ---

func _get_player_color(client_id: int) -> Color:
	var idx : int = 0
	# On cherche l'index du joueur dans la liste ordonnée pour lui donner sa couleur constante
	if Global.joueurs.size() > 0:
		idx = Global.joueurs.find(client_id)
		if idx < 0: idx = 0
	return PLAYER_COLORS[idx % PLAYER_COLORS.size()]

func _setup_avatar_rect(node: TextureRect) -> void:
	node.custom_minimum_size = Vector2(64, 64)
	node.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	node.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED

func _assign_avatar_texture(node: TextureRect, client_id: int) -> void:
	if Global.classe1.has(client_id):
		node.texture = ICON_CLASSE_1
	elif Global.classe2.has(client_id):
		node.texture = ICON_CLASSE_2
	elif Global.classe3.has(client_id):
		node.texture = ICON_CLASSE_3
	else:
		node.texture = null
		
		
		
		
		
		
		
		
		
		
		
############## LOG CODE########################

@onready var log_list = $"DroitPannel/DroitPannelChild/Historique Action"
# Chargement unique pour garantir la performance et la réactivité [cite: 61, 63, 65]
var custom_font = load("res://ressource/fonts/Minecraft 2.ttf")

const MAX_SUMMARIES = 5

var current_turn_label : RichTextLabel = null
var current_turn_text : String = ""

# ── Helper : crée et insère une entrée BBCode dans le log ──────────────────
func _add_log_entry(bbcode_text: String) -> RichTextLabel:
	var margin_container = MarginContainer.new()
	margin_container.add_theme_constant_override("margin_left", 5)
	margin_container.add_theme_constant_override("margin_right", 5)
	margin_container.add_theme_constant_override("margin_top", 10)
	margin_container.size_flags_horizontal = Control.SIZE_EXPAND_FILL

	var label = RichTextLabel.new()
	label.bbcode_enabled = true
	label.fit_content = true
	label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	if custom_font:
		label.add_theme_font_override("normal_font", custom_font)
		label.add_theme_font_override("bold_font", custom_font)
		label.add_theme_font_size_override("normal_font_size", 17)
	label.text = bbcode_text

	margin_container.add_child(label)
	if log_list.get_child_count() >= MAX_SUMMARIES:
		log_list.get_child(0).queue_free()
	log_list.add_child(margin_container)
	return label

# ── Déplacement / lancer de dés ───────────────────────────────────────────
func start_new_turn_log(player_name: String, roll: int, case_name: String, client_id: int = -1):
	var name_color_hex : String = "ffff00"
	if client_id >= 0:
		var col : Color = _get_player_color(client_id)
		name_color_hex = col.to_html(false)
	current_turn_text = "[color=#%s]%s[/color] a fait %d et s'arrête sur [color=aqua]%s[/color]" % [name_color_hex, player_name, roll, case_name]
	current_turn_label = _add_log_entry(current_turn_text)

# ── Achat de propriété ────────────────────────────────────────────────────
func log_achat_propriete(player_name: String, prop_name: String, client_id: int = -1) -> void:
	var name_color_hex : String = "ffff00"
	if client_id >= 0:
		var col : Color = _get_player_color(client_id)
		name_color_hex = col.to_html(false)
	_add_log_entry("[color=#%s]%s[/color] achète [color=gold]%s[/color]" % [name_color_hex, player_name, prop_name])

# ── Construction maison / hôtel ───────────────────────────────────────────
func log_construction(player_name: String, prop_name: String, nb_added: int, total: int, client_id: int = -1) -> void:
	var name_color_hex : String = "ffff00"
	if client_id >= 0:
		var col : Color = _get_player_color(client_id)
		name_color_hex = col.to_html(false)
	var batiment : String
	if total >= 5:
		batiment = "un [color=tomato]hôtel[/color]"
	elif nb_added == 1:
		batiment = "1 [color=lime]maison[/color]"
	else:
		batiment = "%d [color=lime]maisons[/color]" % nb_added
	_add_log_entry("[color=#%s]%s[/color] construit %s sur [color=gold]%s[/color]" % [name_color_hex, player_name, batiment, prop_name])

# ── Mise à jour de l'entrée courante ──────────────────────────────────────
func update_turn_log(extra_info: String):
	if current_turn_label:
		current_turn_text += " " + extra_info
		current_turn_label.text = current_turn_text
