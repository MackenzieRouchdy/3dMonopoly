# pawn_controller.gd
class_name PawnController
extends Node3D

signal step_reached(square_id: int)
signal movement_finished(square_id: int)

var _square_positions : Array[Vector3] = []
var current_square    : int     = 0
var is_moving         : bool    = false
var pawn_offset       : Vector3 = Vector3.ZERO  # offset pour espacer les pions

func init(square_positions: Array[Vector3]) -> void:
	_square_positions = square_positions

func teleport_to(square_id: int) -> void:
	if not _valid(square_id):
		return
	current_square  = square_id
	global_position = _square_positions[square_id] + pawn_offset

func move_to(from_sq: int, to_sq: int, step_duration: float = 0.28) -> void:
	if not _valid(from_sq) or not _valid(to_sq):
		push_error("PawnController.move_to : indices invalides (%d → %d)" % [from_sq, to_sq])
		return
	if is_moving:
		await movement_finished

	is_moving = true
	teleport_to(from_sq)

	var steps : int = (to_sq - from_sq + 40) % 40

	for i in range(1, steps + 1):
		var next_sq : int     = (from_sq + i) % 40
		var dest    : Vector3 = _square_positions[next_sq] + pawn_offset

		# ── Rotation vers la prochaine case ──
		var dir := dest - global_position
		dir.y = 0.0
		if not dir.is_zero_approx():
			look_at(global_position + dir, Vector3.UP)
			rotation.y += PI

		# ── Animation rebond ──
		var mid_pos : Vector3 = global_position.lerp(dest, 0.5) + Vector3(0, 0.4, 0)

		var tw := create_tween().set_trans(Tween.TRANS_SINE).set_ease(Tween.EASE_IN_OUT)
		tw.tween_property(self, "global_position", mid_pos, step_duration * 0.5)
		tw.tween_property(self, "global_position", dest,    step_duration * 0.5)
		await tw.finished

		current_square = next_sq
		step_reached.emit(current_square)

	is_moving = false
	movement_finished.emit(current_square)

func _valid(sq: int) -> bool:
	return sq >= 0 and sq < _square_positions.size()
