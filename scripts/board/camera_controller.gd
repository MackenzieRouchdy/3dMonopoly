# camera_controller.gd
# Caméra du plateau Monopoly 3D — deux modes :
#   • GLOBAL  : vue dessus (bird's eye), voit tout le plateau
#   • FOLLOW  : suit le pion case par case, positionnée à l'extérieur du plateau côté "side"
#
# Usage depuis sandbox_board.gd :
#   _camera.set_global_view()
#   _camera.focus_on_square(square_pos, side)   ← appelé à chaque step du pion

class_name BoardCamera
extends Camera3D

# ── Paramètres exportés (modifiables dans l'inspecteur) ────────────────────
@export var global_height : float = 35.0   ## Hauteur en vue globale
@export var follow_height : float = 10.0   ## Hauteur en mode suivi
@export var follow_dist   : float = 7.0    ## Distance extérieure au plateau (derrière le pion)
@export var lerp_speed    : float = 6.0    ## Vitesse de transition (plus grand = plus rapide)

# ── État interne ────────────────────────────────────────────────────────────
var _target_pos : Vector3 = Vector3.ZERO
var _target_rot : Vector3 = Vector3.ZERO

# ── Cycle de vie ────────────────────────────────────────────────────────────
func _ready() -> void:
	# Démarrer directement en vue globale, sans transition
	_target_pos = Vector3(0, global_height, 0)
	_target_rot = Vector3(-90, 0, 0)
	position         = _target_pos
	rotation_degrees = _target_rot

func _process(delta: float) -> void:
	# Interpolation fluide vers la cible (active en permanence, coût quasi nul quand déjà à destination)
	position         = position.lerp(_target_pos,         lerp_speed * delta)
	rotation_degrees = rotation_degrees.lerp(_target_rot, lerp_speed * delta)


# ══════════════════════════════ API publique ═══════════════════════════════

## Vue d'ensemble du plateau depuis dessus.
## Appelle set_global_view() pour voir tout le plateau.
func set_global_view() -> void:
	_target_pos = Vector3(0, global_height, 0)
	_target_rot = Vector3(-90, 0, 0)

## Focalise la caméra sur une case du plateau.
## [param square_pos]  : position 3D de la case (depuis square_positions[sq])
## [param side]        : côté du plateau  0=Bas  1=Gauche  2=Haut  3=Droite
func focus_on_square(square_pos: Vector3, side: int) -> void:
	_target_pos = _cam_pos_for_side(square_pos, side)
	_target_rot = _look_at_rot(_target_pos, square_pos + Vector3.UP * 0.5)


# ══════════════════════════ Fonctions privées ══════════════════════════════

## Calcule où poser la caméra : à l'extérieur du plateau, côté "side", au-dessus du pion.
func _cam_pos_for_side(sq: Vector3, side: int) -> Vector3:
	match side:
		0: return sq + Vector3(0.0,          follow_height, -follow_dist)  # Bas   → sud
		1: return sq + Vector3(-follow_dist,  follow_height,  0.0        )  # Gauche→ ouest
		2: return sq + Vector3(0.0,          follow_height,  follow_dist)  # Haut  → nord
		3: return sq + Vector3(follow_dist,   follow_height,  0.0        )  # Droite→ est
		_: return sq + Vector3(0.0,          follow_height, -follow_dist)

## Calcule les rotation_degrees pour qu'on regarde [to_pos] depuis [from_pos].
func _look_at_rot(from_pos: Vector3, to_pos: Vector3) -> Vector3:
	var dir := (to_pos - from_pos).normalized()
	if dir.is_zero_approx():
		return Vector3(-90.0, 0.0, 0.0)
	var b := Basis.looking_at(dir, Vector3.UP)
	return b.get_euler() * (180.0 / PI)
