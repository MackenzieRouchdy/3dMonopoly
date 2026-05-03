extends Control

# --- Chargement des icônes ---
const ICON_CLASSE_1 = preload("res://design_raw/ui_ux/voleur_classe.png")
const ICON_CLASSE_2 = preload("res://design_raw/ui_ux/double_classe.png")
const ICON_CLASSE_3 = preload("res://design_raw/ui_ux/case_depart_classe.png")

# --- Références existantes ---
@onready var player1_name = $LeftPanel/Margin/PlayersContainer/Player1/MarginContainer/ElementsPlayer/VBoxContainer/P1_Name
@onready var player2_name = $LeftPanel/Margin/PlayersContainer/Player2/MarginContainer/ElementsPlayer/VBoxContainer/P2_Name
@onready var player3_name = $LeftPanel/Margin/PlayersContainer/Player3/MarginContainer/ElementsPlayer/VBoxContainer/P3_Name
@onready var player4_name = $LeftPanel/Margin/PlayersContainer/Player4/MarginContainer/ElementsPlayer/VBoxContainer/P4_Name

@onready var player1_avatar = $LeftPanel/Margin/PlayersContainer/Player1/MarginContainer/ElementsPlayer/Avatar
@onready var player2_avatar = $LeftPanel/Margin/PlayersContainer/Player2/MarginContainer/ElementsPlayer/Avatar
@onready var player3_avatar = $LeftPanel/Margin/PlayersContainer/Player3/MarginContainer/ElementsPlayer/Avatar
@onready var player4_avatar = $LeftPanel/Margin/PlayersContainer/Player4/MarginContainer/ElementsPlayer/Avatar

var _slot_labels : Array
var _slot_avatars : Array

func _ready() -> void:
	_slot_labels = [player1_name, player2_name, player3_name, player4_name]
	_slot_avatars = [player1_avatar, player2_avatar, player3_avatar, player4_avatar]
	
	# Initialisation des joueurs présents
	for i in range(Global.lobby_players.size()):
		var player_data = Global.lobby_players[i]
		var c_id = int(player_data["clientID"])
		
		# 1. Texte du pseudo
		_slot_labels[i].text = player_data["username"]
		
		# 2. Configuration et attribution de l'Avatar
		var avatar_node = _slot_avatars[i]
		_setup_avatar_rect(avatar_node)
		_assign_avatar_texture(avatar_node, c_id)

# --- Fonction pour forcer le 64x64 propre ---
func _setup_avatar_rect(node: TextureRect) -> void:
	node.custom_minimum_size = Vector2(64, 64)
	node.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	node.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED

# --- Fonction pour trouver la texture selon les tableaux Global ---
func _assign_avatar_texture(node: TextureRect, client_id: int) -> void:
	if Global.classe1.has(client_id):
		node.texture = ICON_CLASSE_1
	elif Global.classe2.has(client_id):
		node.texture = ICON_CLASSE_2
	elif Global.classe3.has(client_id):
		node.texture = ICON_CLASSE_3
	else:
		node.texture = null # Cas où aucune classe n'est trouvée
