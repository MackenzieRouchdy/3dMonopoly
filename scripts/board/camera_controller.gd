extends Camera3D

# ── Paramètres exportés (modifiables dans l'inspecteur) ────────────────────
@export var global_height : float = 15.0   ## Hauteur en vue globale
@export var follow_height : float = 10.0   ## Hauteur en mode suivi
@export var follow_dist   : float = 2.0    ## Distance extérieure au plateau
@export var lerp_speed    : float = 6.0    ## Vitesse de transition

# ── État interne ────────────────────────────────────────────────────────────
var _target_pos : Vector3 = Vector3.ZERO
var _target_rot : Vector3 = Vector3.ZERO

# ── Cycle de vie ────────────────────────────────────────────────────────────
func _ready() -> void:
	_target_pos = Vector3(0, global_height, 0)
	_target_rot = Vector3(-90, 0, 0)
	position         = _target_pos
	rotation_degrees = _target_rot

func _process(delta: float) -> void:
	position         = position.lerp(_target_pos,         lerp_speed * delta)
	rotation_degrees = rotation_degrees.lerp(_target_rot, lerp_speed * delta)


# ══════════════════════════════ API publique ═══════════════════════════════

func set_global_view() -> void:
	_target_pos = Vector3(0, global_height, 0)
	_target_rot = Vector3(-90, 0, 0)

func focus_on_square(square_pos: Vector3, side: int) -> void:
	_target_pos = _cam_pos_for_side(square_pos, side)
	_target_rot = _look_at_rot(_target_pos, square_pos + Vector3.UP * 0.5)


# ══════════════════════════ Fonctions privées ══════════════════════════════

func _cam_pos_for_side(sq: Vector3, side: int) -> Vector3:
	match side:
		0: return sq + Vector3(0.0,          follow_height,  follow_dist)  # Bas    → Z+
		1: return sq + Vector3(-follow_dist,  follow_height,  0.0        )  # Gauche → X-
		2: return sq + Vector3(0.0,          follow_height, -follow_dist)  # Haut   → Z-
		3: return sq + Vector3(follow_dist,   follow_height,  0.0        )  # Droite → X+
		_: return sq + Vector3(0.0,          follow_height,  follow_dist)

func _look_at_rot(from_pos: Vector3, to_pos: Vector3) -> Vector3:
	var dir := (to_pos - from_pos).normalized()
	if dir.is_zero_approx():
		return Vector3(-90.0, 0.0, 0.0)
	var b := Basis.looking_at(dir, Vector3.UP)
	return b.get_euler() * (180.0 / PI)
