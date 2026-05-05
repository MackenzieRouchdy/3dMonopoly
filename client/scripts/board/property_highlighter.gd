# property_highlighter.gd
extends Node3D

const PLAYER_COLORS : Array = [
	Color(0.9, 0.15, 0.15, 0.45),
	Color(0.15, 0.35, 0.9,  0.45),
	Color(0.15, 0.75, 0.25, 0.45),
	Color(0.95, 0.80, 0.10, 0.45),
]

# Mêmes couleurs que PLAYER_COLORS mais en alpha plein, pour le texte des labels.
const PLAYER_LABEL_COLORS : Array = [
	Color(0.95, 0.20, 0.20),
	Color(0.20, 0.45, 0.95),
	Color(0.20, 0.80, 0.30),
	Color(0.98, 0.82, 0.15),
]

@export var quad_height_offset  : float = 0.05
@export var label_height_offset : float = 2.2     # nettement au-dessus des noms de pions (max 1.65)
@export var fade_duration       : float = 0.5

var _quads            : Dictionary     = {}
var _labels           : Dictionary     = {}   # property_id → Label3D ("Loyer Mxxx")
var _width_cases      : float          = 1.007
var _height_cases     : float          = 1.66
var _height_land      : float          = 0.356
var _actual_positions : Array[Vector3] = []


func init(square_positions: Array[Vector3], width: float = 1.007, height: float = 1.66,height_land : float = 0.356) -> void:
	_width_cases      = width
	_height_cases     = height
	_height_land      = height_land
	_actual_positions = square_positions
	print("PropertyHighlighter init: ", _actual_positions.size(), " positions")


func highlight_property(property_id: int, owner_client_id: int, nb_houses: int = 0) -> void:
	if property_id < 0 or property_id >= _actual_positions.size() or property_id % 10 == 0:
		push_warning("highlight_property: property_id %d invalide, size=%d" % [property_id, _actual_positions.size()])
		return

	# On garde le label si déjà existant pour pouvoir le rafraîchir,
	# mais on retire l'ancien quad pour pouvoir le redessiner proprement.
	_clear_quad_only(property_id)
	_create_or_update_label(property_id, owner_client_id, nb_houses)

	var color : Color   = _get_player_color(owner_client_id)
	var pos   : Vector3 = _actual_positions[property_id]
	var side  : int     = _get_side(property_id)

	print("Quad pour case %d → pos=%s" % [property_id, pos])

	var mi   := MeshInstance3D.new()
	var mesh := PlaneMesh.new()

	# Identifier si la case est spéciale (Gares et Compagnies)
	var is_special = property_id in [5, 12, 15, 25, 28, 35]

	# Dimensions et décalages
	var current_height = _height_cases if is_special else (_height_cases - _height_land)
	var offset_h = _height_cases if is_special else (_height_cases + _height_land)

	# Définir la taille du mesh (side % 2 == 0 correspond à side 0 ou 2)
	if side % 2 == 0:
		mesh.size = Vector2(_width_cases, current_height)
	else:
		mesh.size = Vector2(current_height, _width_cases)

	# Position
	var w_half = _width_cases / 2.0
	var h_half = offset_h / 2.0

	# Appliquer les modifications de position
	match side:
		0:
			pos.x += w_half
			pos.z += h_half
		1:
			pos.x -= h_half
			pos.z += w_half
		2:
			pos.x -= w_half
			pos.z -= h_half
		3:
			pos.x += h_half
			pos.z -= w_half

	mi.mesh = mesh

	var mat := StandardMaterial3D.new()
	mat.albedo_color     = Color(color.r, color.g, color.b, 0.0)
	mat.transparency     = BaseMaterial3D.TRANSPARENCY_ALPHA
	mat.shading_mode     = BaseMaterial3D.SHADING_MODE_UNSHADED
	mat.cull_mode        = BaseMaterial3D.CULL_DISABLED
	mi.material_override = mat

	# top_level = true : ignore les transforms du parent -> position absolue garantie
	mi.top_level = true
	add_child(mi)
	mi.global_position = pos + Vector3(0, quad_height_offset, 0)
	print("Quad global_position après set = ", mi.global_position)
	_quads[property_id] = mi

	var tw := create_tween().set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
	tw.tween_property(mat, "albedo_color:a", color.a, fade_duration)

func clear_property(property_id: int) -> void:
	# Retire à la fois le quad ET le label
	_clear_quad_only(property_id)
	if _labels.has(property_id):
		var lbl = _labels[property_id]
		if is_instance_valid(lbl):
			lbl.queue_free()
		_labels.erase(property_id)

# Retire seulement le quad de surbrillance (pas le label) — utilisé en interne
# quand on rafraîchit une case déjà highlightée.
func _clear_quad_only(property_id: int) -> void:
	if not _quads.has(property_id):
		return
	var mi = _quads[property_id]
	if not is_instance_valid(mi):
		_quads.erase(property_id)
		return
	if is_instance_valid(mi):
		mi.queue_free()
	_quads.erase(property_id)

func clear_all() -> void:
	for pid in _quads.keys():
		clear_property(pid)

func update_owner(property_id: int, new_owner_client_id: int) -> void:
	highlight_property(property_id, new_owner_client_id)


# Crée ou met à jour le label "Loyer Mxxx" au-dessus de la case.
func _create_or_update_label(property_id: int, owner_client_id: int, nb_houses: int) -> void:
	var label : Label3D = null
	if _labels.has(property_id) and is_instance_valid(_labels[property_id]):
		label = _labels[property_id]
	else:
		label = Label3D.new()
		label.billboard            = BaseMaterial3D.BILLBOARD_ENABLED
		label.no_depth_test        = true
		label.fixed_size           = true
		label.pixel_size           = 0.0011
		label.font_size            = 26
		label.outline_size         = 5
		label.outline_modulate     = Color(0, 0, 0, 0.9)
		label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
		label.top_level            = true   # position absolue indépendante du parent
		add_child(label)
		_labels[property_id] = label

	# Calcul du loyer (dice_total=7 = moyenne pour les compagnies)
	var data = GameData.PROPERTIES.get(property_id, {})
	var prop_type : String = data.get("type", "")
	var rent : int = MonopolyLogic.get_rent(property_id, nb_houses, 7, owner_client_id)
	var rent_text : String
	match prop_type:
		"utility":
			# Affiche le multiplicateur, qui est plus parlant que le loyer pour 7
			var nb_util = MonopolyLogic.count_owned_type(owner_client_id, "utility")
			var mult : int = 10 if nb_util >= 2 else 4
			rent_text = "Loyer ×%d (dés)" % mult
		_:
			rent_text = "Loyer M%d" % rent

	label.text             = rent_text
	label.modulate         = _get_label_color(owner_client_id)
	# Centre le label sur la case (même offset que le quad de surbrillance)
	# au lieu de le placer sur le coin marqueur — sinon il flotte au milieu du plateau.
	label.global_position  = _case_center(property_id) + Vector3(0, label_height_offset, 0)


# Calcule le centre de la case (à plat sur le plateau), en partant du marqueur
# qui est à un coin et en appliquant le décalage selon le côté.
func _case_center(property_id: int) -> Vector3:
	var pos  : Vector3 = _actual_positions[property_id]
	var side : int     = _get_side(property_id)
	var is_special : bool = property_id in [5, 12, 15, 25, 28, 35]
	var offset_h : float = _height_cases if is_special else (_height_cases + _height_land)
	var w_half : float = _width_cases / 2.0
	var h_half : float = offset_h / 2.0
	match side:
		0:
			pos.x += w_half
			pos.z += h_half
		1:
			pos.x -= h_half
			pos.z += w_half
		2:
			pos.x -= w_half
			pos.z -= h_half
		3:
			pos.x += h_half
			pos.z -= w_half
	return pos


# Met à jour seulement le texte du label (pas le quad coloré) — utilisé
# quand on construit des maisons : le loyer change mais l'highlight existe déjà.
func update_label(property_id: int, owner_client_id: int, nb_houses: int) -> void:
	if not _labels.has(property_id):
		return
	_create_or_update_label(property_id, owner_client_id, nb_houses)


# Permet de rafraîchir tous les labels (utile quand un joueur achète une
# nouvelle gare/compagnie : le loyer des autres gares/compagnies change).
func refresh_all_labels() -> void:
	for pid in _labels.keys():
		var owner = Global.proprietes_joueurs.get(pid, -1)
		if owner == -1:
			continue
		var nb_houses = Global.maisons_proprietes.get(pid, 0)
		_create_or_update_label(pid, owner, nb_houses)


func _get_label_color(client_id: int) -> Color:
	var idx : int = 0
	if Global.joueurs.size() > 0:
		idx = Global.joueurs.find(client_id)
		if idx < 0:
			idx = 0
	return PLAYER_LABEL_COLORS[idx % PLAYER_LABEL_COLORS.size()]


func _get_player_color(client_id: int) -> Color:
	var idx : int = 0
	if Global.joueurs.size() > 0:
		idx = Global.joueurs.find(client_id)
		if idx < 0:
			idx = 0
	return PLAYER_COLORS[idx % PLAYER_COLORS.size()]

func _get_side(sq: int) -> int:
	if sq < 10: return 0
	if sq < 20: return 1
	if sq < 30: return 2
	return 3
