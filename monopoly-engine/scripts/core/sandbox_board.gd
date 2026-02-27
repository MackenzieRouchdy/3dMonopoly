extends Node3D
class_name SandboxBoard

var active_map_id : int
var active_map_name : String
var square_nodes : Array[Node3D]
var theme_config : Dictionary

func load_map(map_id: int) -> void:
	var file = FileAccess.open("res://maps/%d/theme.json" % map_id, FileAccess.READ)
	if file == null:
		push_error("Impossible de charger le thème %d" % map_id)
		return
	var json = JSON.parse_string(file.get_as_text())
	file.close()
	theme_config = json
	active_map_id = map_id
	active_map_name = json["name"]
	apply_textures()

func apply_textures() -> void:
	for i in range(square_nodes.size()):
		var node = square_nodes[i]
		var mesh_instance = node.get_node("MeshInstance3D")
		var texture_path = ""
		
		# UIManager doit avoir appelé set_space_data() avant apply_textures()
		if _space_data.has(i):
			var space = _space_data[i]
			var texture_key = space["color_group"] if space["color_group"] != "" else space["type_name"]
			texture_path = theme_config["square_textures"].get(texture_key, "")
		
		if texture_path != "":
			var texture = load(texture_path)
			var material = StandardMaterial3D.new()
			material.albedo_texture = texture
			mesh_instance.set_surface_override_material(0, material)

# appelé par UIManager pour fournir les données des cases
var _space_data : Dictionary = {}
func set_space_data(index: int, color_group: String, type_name: String) -> void:
	_space_data[index] = {
		"color_group": color_group,
		"type_name": type_name
	}

func refresh_square(space_index: int, owner_id: int, houses: int, has_hotel: bool) -> void:
	var node = square_nodes[space_index]
	var mesh_instance = node.get_node("MeshInstance3D")
	
	if owner_id != -1:
		_show_owner_flag(node, owner_id)
	if houses > 0:
		_show_houses(node, houses)
	if has_hotel:
		_show_hotel(node)

func highlight_square(space_index: int, color: Color) -> void:
	var mesh_instance = square_nodes[space_index].get_node("MeshInstance3D")
	var material = mesh_instance.get_surface_override_material(0).duplicate()
	material.albedo_color = color
	mesh_instance.set_surface_override_material(0, material)
	
	await get_tree().create_timer(1.0).timeout
	apply_textures()

func move_pawn(player_id: int, from_index: int, to_index: int) -> void:
	var pawn = get_node("Pawns/Player_%d" % player_id)
	var target_pos = square_nodes[to_index].global_position
	
	var tween = create_tween()
	tween.tween_property(pawn, "global_position", target_pos, 0.5)
	await tween.finished

# à implémenter 
func _show_owner_flag(node: Node3D, owner_id: int) -> void:
	pass

func _show_houses(node: Node3D, count: int) -> void:
	pass

func _show_hotel(node: Node3D) -> void:
	pass
