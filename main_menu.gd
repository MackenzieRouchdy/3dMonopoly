extends Control


# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	pass # Replace with function body.



func _on_create_button_pressed() -> void:
	var err = get_tree().change_scene_to_file("res://scenes/Menu/LobbyCreate.tscn")
	if err != OK:
		push_error("Erreur changement de scène : " + str(err))


func _on_join_button_pressed() -> void:
	var err = get_tree().change_scene_to_file("res://scenes/Menu/Lobby_Join.tscn")
	if err != OK:
		push_error("Erreur changement de scène : " + str(err))
# Called every frame. 'delta' is the elapsed time since the previous frame.
func _process(delta: float) -> void:
	pass
