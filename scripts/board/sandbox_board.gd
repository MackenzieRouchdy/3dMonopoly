# sandbox_board.gd
extends Node3D

var square_positions: Array[Vector3] = []
var square_nodes: Array[Node3D] = []
var board_model = null

func _ready() -> void:
	if has_node("Pannel"):
		$Pannel.hide()
	
	load_board_model()
	setup_square_positions()
	create_square_nodes()
	
	if has_node("Camera3D"):
		$Camera3D.position = Vector3(0, 23, 0)
		$Camera3D.look_at(Vector3(0, 0, 0), Vector3(0, 0, -1))

func load_board_model() -> void:
	var generic_board_scene = load("res://assets/models/board/plateau_gen.glb")
	if generic_board_scene:
		var generic_board = generic_board_scene.instantiate()
		generic_board.position = Vector3(0, 0, 0)
		add_child(generic_board)
		print("✅ Generic board (plateau_gen) loaded")
	else:
		push_error("❌ Failed to load plateau_gen.glb")
	
	add_board_plane()
	
	var map_scene = load("res://assets/models/board/classic_map.glb")
	if map_scene:
		board_model = map_scene.instantiate()
		add_child(board_model)
		print("✅ Classic map (decoration) loaded")
	else:
		push_error("❌ Failed to load classic_map.glb")

func add_board_plane() -> void:
	var texture = load("res://design_raw/textures_sources/board-basic.png")
	if not texture:
		push_error("❌ Failed to load board-basic.png")
		return
	
	var mesh_instance = MeshInstance3D.new()
	var plane = PlaneMesh.new()
	plane.size = Vector2(13.0, 13.0)
	mesh_instance.mesh = plane
	
	var material = StandardMaterial3D.new()
	material.albedo_texture = texture
	mesh_instance.material_override = material
	
	# Sit right on top of plateau_gen surface (AABB height = 0.2)
	mesh_instance.position = Vector3(0, 0.25, 0)
	add_child(mesh_instance)
	print("✅ Board texture plane added (13x13 at y=0.25)")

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
	
	print("✅ Setup ", square_positions.size(), " square positions")

func create_square_nodes() -> void:
	for i in range(square_positions.size()):
		var square_node = Node3D.new()
		square_node.name = "Square_" + str(i)
		square_node.position = square_positions[i]
		add_child(square_node)
		square_nodes.append(square_node)
	print("✅ Created ", square_nodes.size(), " square nodes")

func create_debug_markers() -> void:
	var corner_indices = [0, 10, 20, 30]
	for i in range(square_positions.size()):
		var mesh_instance = MeshInstance3D.new()
		var sphere = SphereMesh.new()
		sphere.radius = 2.0
		sphere.height = 9.0
		mesh_instance.mesh = sphere
		var material = StandardMaterial3D.new()
		material.albedo_color = Color(1, 0, 0) if i in corner_indices else Color(1, 1, 0)
		mesh_instance.material_override = material
		mesh_instance.position = square_positions[i]
		add_child(mesh_instance)
	print("✅ Created debug markers")

func get_square_position(square_id: int) -> Vector3:
	if square_id >= 0 and square_id < square_positions.size():
		return square_positions[square_id]
	return Vector3.ZERO
