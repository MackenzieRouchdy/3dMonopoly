extends Camera3D

@export var global_height : float = 20.0
@export var follow_height : float = 2.5
@export var follow_dist   : float = 4.0
@export var lerp_speed    : float = 6.0

var _target_pos  : Vector3 = Vector3.ZERO
var _target_rot  : Vector3 = Vector3.ZERO

# Screen shake
var _shake_intensity : float = 0.0
var _shake_duration  : float = 0.0
var _shake_elapsed   : float = 0.0
var _shake_active    : bool  = false

func _ready() -> void:
	_target_pos = Vector3(-5, 20, -5)
	_target_rot = Vector3(-90, 0, 0)
	position         = _target_pos
	rotation_degrees = _target_rot

func _process(delta: float) -> void:
	var shake_offset := Vector3.ZERO

	if _shake_active:
		_shake_elapsed += delta
		var progress := _shake_elapsed / _shake_duration
		if progress >= 1.0:
			_shake_active = false
			_shake_elapsed = 0.0
		else:
			# Intensité décroissante
			var current_intensity := _shake_intensity * (1.0 - progress)
			shake_offset = Vector3(
				randf_range(-current_intensity, current_intensity),
				randf_range(-current_intensity, current_intensity),
				0.0
			)

	position         = position.lerp(_target_pos, lerp_speed * delta) + shake_offset
	rotation_degrees = rotation_degrees.lerp(_target_rot, lerp_speed * delta)


# ══════════════════════════════ API publique ═══════════════════════════════

func set_global_view() -> void:
	_target_pos = Vector3(-5, 20, -5)
	_target_rot = Vector3(-90, 0, 0)

func focus_on_square(square_pos: Vector3, side: int) -> void:
	_target_pos = _cam_pos_for_side(square_pos, side)
	_target_rot = _look_at_rot(_target_pos, square_pos + Vector3.UP * 1.5)

func set_pawn_view(pawn_pos: Vector3, side: int) -> void:
	var back : Vector3
	match side:
		0: back = Vector3( 0.0,  0.0,  2.5)
		1: back = Vector3(-2.5,  0.0,  0.0)
		2: back = Vector3( 0.0,  0.0, -2.5)
		3: back = Vector3( 2.5,  0.0,  0.0)
		_: back = Vector3( 0.0,  0.0,  2.5)
	_target_pos = pawn_pos + back + Vector3(0, 1.2, 0)
	_target_rot = _look_at_rot(_target_pos, pawn_pos + Vector3(0, 0.5, 0))

## Déclenche un screen shake
## [param duration]  : durée en secondes
## [param intensity] : amplitude en unités monde (0.1 = léger, 0.5 = fort)
func shake(duration: float = 0.4, intensity: float = 0.2) -> void:
	_shake_duration  = duration
	_shake_intensity = intensity
	_shake_elapsed   = 0.0
	_shake_active    = true


# ══════════════════════════ Fonctions privées ══════════════════════════════

func _cam_pos_for_side(sq: Vector3, side: int) -> Vector3:
	match side:
		0: return sq + Vector3(0.0,          follow_height,  follow_dist)
		1: return sq + Vector3(-follow_dist,  follow_height,  0.0        )
		2: return sq + Vector3(0.0,          follow_height, -follow_dist)
		3: return sq + Vector3(follow_dist,   follow_height,  0.0        )
		_: return sq + Vector3(0.0,          follow_height,  follow_dist)

func _look_at_rot(from_pos: Vector3, to_pos: Vector3) -> Vector3:
	var dir := (to_pos - from_pos).normalized()
	if dir.is_zero_approx():
		return Vector3(-90.0, 0.0, 0.0)
	var b := Basis.looking_at(dir, Vector3.UP)
	return b.get_euler() * (180.0 / PI)
