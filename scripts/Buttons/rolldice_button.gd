extends Control

@onready var button = $BoutonRollDice

var target_scale := Vector2.ONE
var current_tween: Tween

func _ready() -> void:
	pivot_offset = size / 2

func _process(delta: float) -> void:
	if button == null:
		return

	if button.is_pressed():
		target_scale = Vector2(0.96, 0.96)
	elif button.is_hovered():
		target_scale = Vector2(1.04, 1.04)
	else:
		target_scale = Vector2(1.0, 1.0)

	if scale != target_scale:
		_animate_scale(target_scale)

func _animate_scale(new_scale: Vector2) -> void:
	if current_tween:
		current_tween.kill()

	current_tween = create_tween()
	current_tween.tween_property(self, "scale", new_scale, 0.1)
