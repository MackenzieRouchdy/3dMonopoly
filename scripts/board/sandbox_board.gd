extends Node3D

var square_positions: Array[Vector3] = []

func _ready() -> void:
	
	var map_to_load = Global.current_map_name
	
	load_map(map_to_load)
	
	setup_square_positions()

func load_map(map_name: String) -> void:
	var path = "res://assets/models/board/" + map_name + ".tscn"
	var map_resource = load(path) # load() accepte les variables, contrairement à preload()
	if map_resource:
		var map = map_resource.instantiate()
		add_child(map)

func setup_square_positions() -> void:
	var board_size = 10.0
	var square_spacing = board_size / 10.0
	var offset = board_size / 2.0
	var offset_x = 0.6
	var offset_z = 0.6
	
	for i in range(11):
		square_positions.append(Vector3(offset - (i * square_spacing) + offset_x, 0.0, -offset + offset_z))
	for i in range(1, 10):
		square_positions.append(Vector3(-offset + offset_x, 0.0, -offset + (i * square_spacing) + offset_z))
	for i in range(11):
		square_positions.append(Vector3(-offset + (i * square_spacing) + offset_x, 0.0, offset + offset_z))
	for i in range(1, 10):
		square_positions.append(Vector3(offset + offset_x, 0.0, offset - (i * square_spacing) + offset_z))

func get_square_position(square_id: int) -> Vector3:
	if square_id >= 0 and square_id < square_positions.size():
		return square_positions[square_id]
	return Vector3.ZERO
