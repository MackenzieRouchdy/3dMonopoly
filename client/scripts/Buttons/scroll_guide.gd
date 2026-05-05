extends TextureButton

@export var scroll_container: ScrollContainer
@export var target_label: Control

func _ready() -> void:
	pressed.connect(_on_pressed)

func _on_pressed() -> void:
	if scroll_container == null or target_label == null:
		push_warning("ScrollContainer ou target_label non assigné.")
		return

	await get_tree().process_frame

	scroll_container.scroll_vertical = max(0, int(target_label.position.y) - 20)
