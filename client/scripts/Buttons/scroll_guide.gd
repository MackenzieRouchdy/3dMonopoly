extends TextureButton

@export var scroll_container: ScrollContainer
@export var target_label: Control
@export var duration: float = 0.35

var tween: Tween

func _ready() -> void:
	pressed.connect(_on_pressed)

func _on_pressed() -> void:
	if scroll_container == null:
		push_warning("ScrollContainer non assigné.")
		return

	if target_label == null:
		push_warning("Target label non assigné.")
		return

	await get_tree().process_frame

	var target_scroll: int = max(0, int(target_label.position.y))

	if tween != null:
		tween.kill()

	tween = create_tween()
	tween.tween_property(
		scroll_container,
		"scroll_vertical",
		target_scroll,
		duration
	).set_trans(Tween.TRANS_SINE).set_ease(Tween.EASE_IN_OUT)
