extends Control

# --- Chargement des icônes ---
const ICON_CLASSE_1 = preload("res://design_raw/ui_ux/voleur_classe.png")
const ICON_CLASSE_2 = preload("res://design_raw/ui_ux/double_classe.png")
const ICON_CLASSE_3 = preload("res://design_raw/ui_ux/case_depart_classe.png")

const PLAYER_COLORS : Array = [
	Color(0.9, 0.15, 0.15, 0.45), # Rouge
	Color(0.15, 0.35, 0.9,  0.45), # Bleu
	Color(0.15, 0.75, 0.25, 0.45), # Vert
	Color(0.95, 0.80, 0.10, 0.45), # Jaune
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
