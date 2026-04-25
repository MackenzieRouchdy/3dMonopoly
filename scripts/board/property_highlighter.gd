# property_highlighter.gd
extends Node3D

const PLAYER_COLORS : Array = [
	Color(0.9, 0.15, 0.15, 0.45),
	Color(0.15, 0.35, 0.9,  0.45),
	Color(0.15, 0.75, 0.25, 0.45),
	Color(0.95, 0.80, 0.10, 0.45),
]

@export var quad_height_offset : float = 0.05
@export var fade_duration      : float = 0.5

var _quads            : Dictionary     = {}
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


func highlight_property(property_id: int, owner_client_id: int) -> void:
	if property_id < 0 or property_id >= _actual_positions.size() or property_id % 10 == 0:
		push_warning("highlight_property: property_id %d invalide, size=%d" % [property_id, _actual_positions.size()])
		return

	clear_property(property_id)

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
	if not _quads.has(property_id):
		return
	var mi = _quads[property_id]
	if not is_instance_valid(mi):
		_quads.erase(property_id)
		return
	var mat = mi.material_override
	if mat:
		var tw := create_tween().set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_IN)
		tw.tween_property(mat, "albedo_color:a", 0.0, fade_duration * 0.5)
		await tw.finished
	if is_instance_valid(mi):
		mi.queue_free()
	_quads.erase(property_id)

func clear_all() -> void:
	for pid in _quads.keys():
		clear_property(pid)

func update_owner(property_id: int, new_owner_client_id: int) -> void:
	highlight_property(property_id, new_owner_client_id)


func _get_player_color(client_id: int) -> Color:
	var idx : int = 0
	if Global.joueurs.size() > 0:
		idx = Global.joueurs.find(client_id)
		if idx < 0:
			idx = 0
	return PLAYER_COLORS[idx % PLAYER_COLORS.size()]

func _get_side(sq: int) -> int:
	if sq < 10: return 0
	if sq < 19: return 1
	if sq < 30: return 2
	return 3
