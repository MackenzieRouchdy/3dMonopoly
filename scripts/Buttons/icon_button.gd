extends TextureButton

var target_scale := Vector2.ONE
var current_tween: Tween

func _ready() -> void:
	pivot_offset = size / 2

func _process(delta: float) -> void:
	var new_target := Vector2.ONE

	if is_pressed():
		new_target = Vector2(0.95, 0.95)
	elif is_hovered():
		new_target = Vector2(1.08, 1.08)

	if new_target != target_scale:
		target_scale = new_target
		_animate_scale(target_scale)

func _animate_scale(new_scale: Vector2) -> void:
	if current_tween:
		current_tween.kill()

	current_tween = create_tween()
	current_tween.tween_property(self, "scale", new_scale, 0.08)
