# property_highlighter.gd
extends Node3D

const PLAYER_COLORS : Array = [
	Color(0.9, 0.15, 0.15),   # Joueur 0 — Rouge
	Color(0.15, 0.35, 0.9),   # Joueur 1 — Bleu
	Color(0.15, 0.75, 0.25),  # Joueur 2 — Vert
	Color(0.95, 0.80, 0.10),  # Joueur 3 — Jaune
]

@export var light_energy  : float = 8.0   ## Intensité du projecteur
@export var spot_height   : float = 5.0   ## Hauteur du projecteur au-dessus de la case
@export var spot_angle    : float = 20.0  ## Angle du cône (degrés)
@export var fade_duration : float = 0.8   ## Durée du fade-in

var _lights           : Dictionary     = {}  # { property_id: SpotLight3D }
var _square_positions : Array[Vector3] = []


func init(square_positions: Array[Vector3]) -> void:
	_square_positions = square_positions


# ════════════════════════════ API publique ═════════════════════════════════

func highlight_property(property_id: int, owner_client_id: int) -> void:
	if property_id < 0 or property_id >= _square_positions.size():
		return

	clear_property(property_id)

	var color := _get_player_color(owner_client_id)
	var pos   := _square_positions[property_id]

	var light := SpotLight3D.new()
	light.light_color      = color
	light.light_energy     = 0.0           # démarre à 0 pour le fade-in
	light.spot_range       = spot_height + 2.0
	light.spot_angle       = spot_angle
	light.spot_attenuation = 0.5
	light.global_position  = pos + Vector3(0, spot_height, 0)
	light.rotation_degrees = Vector3(-90, 0, 0)  # pointe vers le bas
	add_child(light)

	_lights[property_id] = light

	# Fade-in progressif
	var tw := create_tween().set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
	tw.tween_property(light, "light_energy", light_energy, fade_duration)

func clear_property(property_id: int) -> void:
	if not _lights.has(property_id):
		return
	var light = _lights[property_id]
	if not is_instance_valid(light):
		_lights.erase(property_id)
		return

	var tw := create_tween().set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_IN)
	tw.tween_property(light, "light_energy", 0.0, fade_duration * 0.5)
	await tw.finished
	if is_instance_valid(light):
		light.queue_free()
	_lights.erase(property_id)

func clear_all() -> void:
	for pid in _lights.keys():
		clear_property(pid)

func update_owner(property_id: int, new_owner_client_id: int) -> void:
	highlight_property(property_id, new_owner_client_id)


# ════════════════════════════ Privé ═══════════════════════════════════════

func _get_player_color(client_id: int) -> Color:
	var idx : int = 0
	if Global.joueurs.size() > 0:
		idx = Global.joueurs.find(client_id)
		if idx < 0:
			idx = 0
	return PLAYER_COLORS[idx % PLAYER_COLORS.size()]
