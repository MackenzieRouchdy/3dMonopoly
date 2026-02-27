extends Node3D
class_name SandboxBoard

var active_map_id : int #id du thème
var active_map_name : String #nom lisible de la map
var square_nodes : Array[Node3D] #noeuds visuels, un par case
var theme_config : Dictionary #données du thème : chemins textures, modèles, palette

func load_map(map_id: int) -> void:
	var file = FileAccess.open("res://maps/%d/theme.json" % map_id, FileAccess.READ)
	var json = JSON.parse_string(file.get_as_text())
	file.close()
	theme_config = json
	active_map_id = map_id
	active_map_name = json["name"]
	apply_textures()

func apply_textures() -> void:
	for i in range(square_nodes.size()):
		var node = square_nodes[i]  # ton Node3D
		var mesh_instance = node.get_node("MeshInstance3D")  # adapte le nom
		
		# récupère le bon chemin texture depuis theme_config
		var space = GameManager.board.get_space(i)
		var texture_key = space.color_group if space.color_group != "" else space.type
		var texture_path = theme_config["square_textures"].get(texture_key, "")
		
		if texture_path != "":
			var texture = load(texture_path)  # charge la texture
			var material = StandardMaterial3D.new()
			material.albedo_texture = texture
			mesh_instance.set_surface_override_material(0, material)

func refresh_square(space_index: int) -> void:
	var node = square_nodes[space_index]
	var space = GameManager.board.get_space(space_index)
	
	# exemple : changer la couleur selon le propriétaire
	var mesh_instance = node.get_node("MeshInstance3D")
	var material = mesh_instance.get_surface_override_material(0)
	
	if space.owner != null:
		# affiche un indicateur de propriété, charge un modèle maison, etc.
		_show_owner_flag(node, space.owner)
	
	if space.houses > 0:
		_show_houses(node, space.houses)
	
	if space.has_hotel:
		_show_hotel(node)

func highlight_square(space_index: int, color: Color) -> void:
	var mesh_instance = square_nodes[space_index].get_node("MeshInstance3D")
	var material = mesh_instance.get_surface_override_material(0).duplicate()
	material.albedo_color = color
	mesh_instance.set_surface_override_material(0, material)
	
	# reset après 1 seconde
	await get_tree().create_timer(1.0).timeout
	apply_textures()  # remet la texture d'origine

func move_pawn(player_id: int, from_index: int, to_index: int) -> void:
	# récupère le Node3D du pion *
	var pawn = get_node("Pawns/Player_%d" % player_id)
	var target_pos = square_nodes[to_index].global_position
	
	# animation via Tween
	var tween = create_tween()
	tween.tween_property(pawn, "global_position", target_pos, 0.5)
	await tween.finishedd
