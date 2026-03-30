# pawn_controller.gd
# Gère le déplacement 3D d'un pion sur le plateau.
# Doit être le script d'un Node3D dont les enfants sont le mesh visuel (Pion1.tscn).
#
# Workflow typique :
#   pawn.init(square_positions)       ← appelé une fois après add_child
#   pawn.teleport_to(0)               ← placement immédiat
#   await pawn.move_to(from_sq, to_sq) ← animation case par case (await-able)
#
# Signaux émis :
#   step_reached(square_id)      ← à chaque case traversée   → caméra se recentre
#   movement_finished(square_id) ← quand le pion est arrivé

class_name PawnController
extends Node3D

# ── Signaux ─────────────────────────────────────────────────────────────────
signal step_reached(square_id: int)
signal movement_finished(square_id: int)

# ── État ────────────────────────────────────────────────────────────────────
var _square_positions : Array[Vector3] = []
var current_square    : int = 0
var is_moving         : bool = false

## [param square_positions] tableau des 40 positions 3D des cases (depuis sandbox_board.gd)
func init(square_positions: Array[Vector3]) -> void:
	_square_positions = square_positions

## Téléporte le pion sur la case [param square_id] sans animation.
func teleport_to(square_id: int) -> void:
	if not _valid(square_id):
		return
	current_square  = square_id
	global_position = _square_positions[square_id]

## Anime le déplacement du pion de [param from_sq] à [param to_sq] (sens monopoly : 0→39).
## [param step_duration] : durée de chaque case en secondes (défaut 0.28 s).
## Await-able : "await pawn.move_to(a, b)" attend la fin de l'animation.
func move_to(from_sq: int, to_sq: int, step_duration: float = 0.28) -> void:
	if not _valid(from_sq) or not _valid(to_sq):
		push_error("PawnController.move_to : indices invalides (%d → %d)" % [from_sq, to_sq])
		return
	if is_moving:
		push_warning("PawnController : déjà en mouvement, appel ignoré")
		return

	is_moving = true
	teleport_to(from_sq)

	var steps : int = (to_sq - from_sq + 40) % 40

	for i in range(1, steps + 1):
		var next_sq : int    = (from_sq + i) % 40
		var dest    : Vector3 = _square_positions[next_sq]

		# Légère courbe en hauteur (rebond) pour chaque pas
		var mid_pos : Vector3 = global_position.lerp(dest, 0.5) + Vector3(0, 0.4, 0)

		var tw := create_tween().set_trans(Tween.TRANS_SINE).set_ease(Tween.EASE_IN_OUT)
		tw.tween_property(self, "global_position", mid_pos, step_duration * 0.5)
		tw.tween_property(self, "global_position", dest,    step_duration * 0.5)
		await tw.finished

		current_square = next_sq
		step_reached.emit(current_square)

	is_moving = false
	movement_finished.emit(current_square)

# ── Utilitaire ───────────────────────────────────────────────────────────────
func _valid(sq: int) -> bool:
	return sq >= 0 and sq < _square_positions.size()
