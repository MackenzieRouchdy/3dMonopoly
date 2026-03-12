# sandbox_board.gd
extends Node3D

var square_positions: Array[Vector3] = []
var square_nodes: Array[Node3D] = []
var board_model = null

func _ready() -> void:
	load_board_model()
	setup_square_positions()
	create_square_nodes()
	create_debug_markers()

func load_board_model() -> void:
	# Charger le plateau générique (structure des 40 cases)
	var generic_board_scene = load("res://assets/models/board/plateau_gen.glb")
	if generic_board_scene:
		var generic_board = generic_board_scene.instantiate()
		generic_board.position = Vector3(0, 0, 0)  # Force le centrage
		add_child(generic_board)
		print("✅ Generic board (plateau_gen) loaded at ", generic_board.position)
	else:
		push_error("❌ Failed to load plateau_gen.glb")
	
	# Charger la map visuelle (décoration)
	var map_scene = load("res://assets/models/board/classic_map.glb")
	if map_scene:
		board_model = map_scene.instantiate()
		add_child(board_model)
		print("✅ Classic map (decoration) loaded")
	else:
		push_error("❌ Failed to load classic_map.glb")

func setup_square_positions() -> void:
	var board_size = 10.0
	var square_spacing = board_size / 10.0
	var offset = board_size / 2.0
	
	# ⚙️ AJUSTE CES VALEURS POUR CENTRER LES SPHÈRES
	var offset_x = 0.6  # Positif = déplace vers la droite, Négatif = vers la gauche
	var offset_z = 0.6  # Positif = déplace vers l'avant, Négatif = vers l'arrière
	
	# Bas (cases 0-10) : de droite à gauche
	for i in range(11):
		var x = offset - (i * square_spacing) + offset_x
		var z = -offset + offset_z
		square_positions.append(Vector3(x, 0.0, z))
	
	# Gauche (cases 11-19) : de bas en haut
	for i in range(1, 10):
		var x = -offset + offset_x
		var z = -offset + (i * square_spacing) + offset_z
		square_positions.append(Vector3(x, 0.0, z))
	
	# Haut (cases 20-30) : de gauche à droite
	for i in range(11):
		var x = -offset + (i * square_spacing) + offset_x
		var z = offset + offset_z
		square_positions.append(Vector3(x, 0.0, z))
	
	# Droite (cases 31-39) : de haut en bas
	for i in range(1, 10):
		var x = offset + offset_x
		var z = offset - (i * square_spacing) + offset_z
		square_positions.append(Vector3(x, 0.0, z))
	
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
	# Couleurs pour les marqueurs
	var corner_indices = [0, 10, 20, 30]  # 4 coins : GO, Prison, Parc gratuit, Allez en prison
	
	for i in range(square_positions.size()):
		var mesh_instance = MeshInstance3D.new()
		var sphere = SphereMesh.new()
		
		# Taille des sphères
		sphere.radius = 2.0
		sphere.height = 9.0
		
		mesh_instance.mesh = sphere
		
		# Matériau coloré
		var material = StandardMaterial3D.new()
		if i in corner_indices:
			material.albedo_color = Color(1, 0, 0)  # Rouge pour les 4 coins
		else:
			material.albedo_color = Color(1, 1, 0)  # Jaune pour les autres cases
		
		mesh_instance.material_override = material
		
		# Positionner le marqueur
		mesh_instance.position = square_positions[i]
		add_child(mesh_instance)
	
	print("✅ Created debug markers")

# Fonction utilitaire pour obtenir la position d'une case
func get_square_position(square_id: int) -> Vector3:
	if square_id >= 0 and square_id < square_positions.size():
		return square_positions[square_id]
	return Vector3.ZERO
