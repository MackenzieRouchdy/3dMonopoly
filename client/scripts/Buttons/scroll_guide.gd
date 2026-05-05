extends TextureButton

@export var scroll_container: ScrollContainer
@export var target_label: Control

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

	scroll_container.scroll_vertical = max(0, int(target_label.position.y) - offset_top)
