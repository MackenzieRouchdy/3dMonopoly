# sandbox_board.gd
extends Node3D

@onready var _camera           = $Camera3D
@onready var _building_manager = $BuildingManager

const PION1_SCENE : PackedScene = preload("res://design_raw/3d_models/Pion1/Pion1.tscn")
const PION2_SCENE : PackedScene = preload("res://design_raw/Pion2/Pion_2.tscn")
const PION3_SCENE : PackedScene = preload("res://design_raw/Pion3/Pion_3.tscn")
const PION4_SCENE : PackedScene = preload("res://design_raw/Pion4/Pion_4.tscn")
const PAWN_SCRIPT               = preload("res://scripts/board/pawn_controller.gd")
const PRISON_SCRIPT             = preload("res://scripts/board/prison_effect.gd")
const GO_SCRIPT                 = preload("res://scripts/board/go_effect.gd")
const HIGHLIGHTER_SCRIPT        = preload("res://scripts/board/property_highlighter.gd")

# Offsets pour espacer les pions sur la même case (4 coins)
# X = gauche/droite, Z = haut/bas de la case (haut/bas de la zone centrale)
const PAWN_OFFSETS : Array = [
	Vector3(-0.22, 0,  0.15),  # Joueur 0 — coin bas-gauche
	Vector3( 0.22, 0,  0.15),  # Joueur 1 — coin bas-droite
	Vector3(-0.22, 0, -0.15),  # Joueur 2 — coin haut-gauche
	Vector3( 0.22, 0, -0.15),  # Joueur 3 — coin haut-droite
]

var square_positions : Array[Vector3] = []

# { client_id: PawnController }
var _pawns         : Dictionary = {}  # { client_id: PawnController }
var _pawn_indices  : Dictionary = {}  # { client_id: int } index pour les offsets
var _pawn_cam_mode : bool       = false
var _followed_id   : int        = -1   # client_id du pion suivi par la caméra

var _prison_effect = null
var _go_effect     = null
var _highlighter   = null

var _spin_from     : SpinBox = null
var _spin_to       : SpinBox = null
var _spin_property : SpinBox = null
var _spin_houses   : SpinBox = null
var _spin_owner    : SpinBox = null


func _ready() -> void:
	load_map(Global.current_map_name)
	setup_square_positions()
	_building_manager.init(square_positions)
	# TEST — à supprimer après
	if Global.joueurs.size() < 2:
		Global.joueurs = [0, 1, 2, 3]
	_spawn_all_pawns()
	_spawn_prison_effect()
	_spawn_go_effect()
	_spawn_highlighter()
	_build_debug_ui()


func load_map(map_name: String) -> void:
	var path     := "res://assets/models/board/" + map_name + ".tscn"
	var resource := load(path) as PackedScene
	if resource:
		add_child(resource.instantiate())
	else:
		push_warning("sandbox_board : carte introuvable : " + path)


func setup_square_positions() -> void:
	var board_size     := 10.947
	var square_spacing := board_size / 10.0
	var offset         := board_size / 2.0
	var ox             := 2.5770
	var oz             := 0.3250
	var y              := 4.4960

	for i in range(11):
		square_positions.append(Vector3(offset - i * square_spacing + ox, y, offset + oz))
	for i in range(1, 10):
		square_positions.append(Vector3(-offset + ox, y, offset - i * square_spacing + oz))
	for i in range(11):
		square_positions.append(Vector3(-offset + i * square_spacing + ox, y, -offset + oz))
	for i in range(1, 10):
		square_positions.append(Vector3(offset + ox, y, -offset + i * square_spacing + oz))

func get_square_position(square_id: int) -> Vector3:
	if square_id >= 0 and square_id < square_positions.size():
		return square_positions[square_id]
	return Vector3.ZERO

func get_square_side(square_id: int) -> int:
	if square_id <= 10: return 0
	if square_id <= 19: return 1
	if square_id <= 30: return 2
	return 3


# ════════════════════════════ Spawn des pions ══════════════════════════════

func _spawn_all_pawns() -> void:
	# Si pas encore de joueurs dans Global (test solo), spawn un seul pion
	var ids : Array = Global.joueurs if Global.joueurs.size() > 0 else [0]

	for i in range(ids.size()):
		var client_id : int = ids[i]
		_spawn_pawn_for(client_id, i)

	# Le premier pion est suivi par défaut
	if ids.size() > 0:
		_followed_id = ids[0]

func _spawn_pawn_for(client_id: int, player_index: int) -> void:
	# Choisir le mesh selon l'index
	var scene : PackedScene
	match player_index % 4:
		0: scene = PION1_SCENE
		1: scene = PION2_SCENE
		2: scene = PION3_SCENE
		3: scene = PION4_SCENE
		_: scene = PION1_SCENE
	var tint : Color = Color(1, 1, 1)

	var wrapper := Node3D.new()
	wrapper.set_script(PAWN_SCRIPT)
	wrapper.name = "Pion_%d" % client_id
	add_child(wrapper)

	var mesh := scene.instantiate()
	wrapper.add_child(mesh)
	mesh.scale = Vector3(0.3, 0.3, 0.3)

	# Appliquer la teinte si nécessaire
	if tint != Color(1, 1, 1):
		_apply_tint(mesh, tint)

	var pawn := wrapper as PawnController
	pawn.init(square_positions)
	pawn.pawn_offset = PAWN_OFFSETS[player_index % PAWN_OFFSETS.size()]
	pawn.teleport_to(0)

	pawn.step_reached.connect(func(sq): _on_pion_step(sq, client_id))
	pawn.movement_finished.connect(func(sq): _on_pion_finished(sq, client_id))

	_pawns[client_id]        = pawn
	_pawn_indices[client_id] = player_index
	print("✅ Pion spawné pour joueur %d à la case 0" % client_id)

func _apply_tint(mesh_node: Node3D, tint: Color) -> void:
	for child in mesh_node.get_children():
		if child is MeshInstance3D:
			var mat := StandardMaterial3D.new()
			mat.albedo_color = tint
			child.material_overlay = mat
		_apply_tint(child, tint)


# ════════════════════════════ Effets ══════════════════════════════════════

func _spawn_prison_effect() -> void:
	var node := Node3D.new()
	node.set_script(PRISON_SCRIPT)
	node.name = "PrisonEffect"
	add_child(node)
	_prison_effect = node

func _spawn_go_effect() -> void:
	var node := Node3D.new()
	node.set_script(GO_SCRIPT)
	node.name = "GoEffect"
	add_child(node)
	_go_effect = node

func _spawn_highlighter() -> void:
	var node := Node3D.new()
	node.set_script(HIGHLIGHTER_SCRIPT)
	node.name = "PropertyHighlighter"
	add_child(node)
	_highlighter = node
	_highlighter.init(square_positions)


# ════════════════════════════ API publique ═════════════════════════════════

func camera_vue_globale() -> void:
	_pawn_cam_mode = false
	_camera.set_global_view()

func camera_vue_pion() -> void:
	_pawn_cam_mode = true
	if _followed_id in _pawns:
		var pawn = _pawns[_followed_id]
		var sq : int = pawn.current_square
		_camera.set_pawn_view(square_positions[sq], get_square_side(sq))

## Déplace le pion d'un joueur spécifique.
## [param client_id] : identifiant du joueur
func move_pion(client_id: int, from_sq: int, to_sq: int) -> void:
	if not _pawns.has(client_id):
		push_warning("move_pion: client_id %d inconnu" % client_id)
		return

	var pawn = _pawns[client_id]

	# Suivre avec la caméra seulement si c'est le pion du joueur local
	if client_id == Global.my_client_id or client_id == _followed_id:
		if not _pawn_cam_mode:
			_camera.focus_on_square(square_positions[from_sq], get_square_side(from_sq))

	print("🎲 Joueur %d : case %d → case %d" % [client_id, from_sq, to_sq])
	await pawn.move_to(from_sq, to_sq)

## Version sans client_id pour le debug (bouge le premier pion)
func move_pion_debug(from_sq: int, to_sq: int) -> void:
	if _pawns.is_empty():
		return
	var first_id : int = _pawns.keys()[0]
	await move_pion(first_id, from_sq, to_sq)

func play_prison_animation(client_id: int = -1) -> void:
	var pawn = _get_pawn(client_id)
	if pawn == null:
		return
	var prison_pos : Vector3 = square_positions[30]
	_prison_effect.play(pawn, prison_pos)
	await _prison_effect.finished
	pawn.current_square = 30

func remove_prison_cage() -> void:
	_prison_effect.remove_cage()

func play_go_animation(is_my_turn: bool = true) -> void:
	if not is_my_turn:
		return
	_go_effect.play(square_positions[0])
	await _go_effect.finished

func highlight_property(property_id: int, owner_client_id: int) -> void:
	_highlighter.highlight_property(property_id, owner_client_id)

func clear_property_highlight(property_id: int) -> void:
	_highlighter.clear_property(property_id)

func clear_all_highlights() -> void:
	_highlighter.clear_all()

func place_buildings(property_id: int, nb_houses: int, has_hotel: bool, owner_client_id: int) -> void:
	_building_manager.update_buildings(property_id, nb_houses, has_hotel, owner_client_id)

func clear_buildings(property_id: int) -> void:
	_building_manager.clear_property(property_id)


# ════════════════════════════ Handlers signaux pion ═══════════════════════

func _on_pion_step(sq: int, client_id: int) -> void:
	# Caméra suit seulement le pion local ou le pion suivi
	if client_id == Global.my_client_id or client_id == _followed_id:
		if _pawn_cam_mode:
			_camera.set_pawn_view(square_positions[sq], get_square_side(sq))
		else:
			_camera.focus_on_square(square_positions[sq], get_square_side(sq))
		if sq == 0:
			play_go_animation(true)

func _on_pion_finished(sq: int, client_id: int) -> void:
	print("✅ Joueur %d arrivé à la case %d" % [client_id, sq])


# ════════════════════════════ Utilitaires ═════════════════════════════════

func _get_pawn(client_id: int):
	if client_id == -1:
		# Retourner le pion local par défaut
		if Global.my_client_id in _pawns:
			return _pawns[Global.my_client_id]
		elif not _pawns.is_empty():
			return _pawns[_pawns.keys()[0]]
		return null
	if _pawns.has(client_id):
		return _pawns[client_id]
	return null


# ════════════════════════════ UI de test ═══════════════════════════════════

func _build_debug_ui() -> void:
	var canvas := CanvasLayer.new()
	canvas.name = "DebugUI"
	add_child(canvas)

	var root := Control.new()
	root.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	root.mouse_filter = Control.MOUSE_FILTER_IGNORE
	canvas.add_child(root)

	var vbox := VBoxContainer.new()
	vbox.set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT)
	vbox.offset_left  = -220.0
	vbox.offset_right = -10.0
	vbox.add_theme_constant_override("separation", 8)
	root.add_child(vbox)

	# ── Caméras ──
	var btn_global := Button.new()
	btn_global.text       = "🌍 Vue globale"
	btn_global.focus_mode = Control.FOCUS_NONE
	btn_global.pressed.connect(func(): camera_vue_globale())
	vbox.add_child(btn_global)

	var btn_pawn := Button.new()
	btn_pawn.text       = "🎮 Vue pion"
	btn_pawn.focus_mode = Control.FOCUS_NONE
	btn_pawn.pressed.connect(func(): camera_vue_pion())
	vbox.add_child(btn_pawn)

	# ── Déplacer le pion ──
	vbox.add_child(_make_separator("── Déplacer le pion ──"))

	var hbox_from := HBoxContainer.new()
	vbox.add_child(hbox_from)
	hbox_from.add_child(_make_label_ui("Départ  : "))
	_spin_from = _make_spinbox(0, 39, 0)
	hbox_from.add_child(_spin_from)

	var hbox_to := HBoxContainer.new()
	vbox.add_child(hbox_to)
	hbox_to.add_child(_make_label_ui("Arrivée : "))
	_spin_to = _make_spinbox(0, 39, 6)
	hbox_to.add_child(_spin_to)

	var btn_move := Button.new()
	btn_move.text       = "▶  Lancer l'animation"
	btn_move.focus_mode = Control.FOCUS_NONE
	btn_move.pressed.connect(func(): move_pion_debug(int(_spin_from.value), int(_spin_to.value)))
	vbox.add_child(btn_move)

	# ── Bâtiment ──
	vbox.add_child(_make_separator("── Bâtiment de test ──"))

	var hbox_prop := HBoxContainer.new()
	vbox.add_child(hbox_prop)
	hbox_prop.add_child(_make_label_ui("Case     : "))
	_spin_property = _make_spinbox(0, 39, 1)
	hbox_prop.add_child(_spin_property)

	var hbox_houses := HBoxContainer.new()
	vbox.add_child(hbox_houses)
	hbox_houses.add_child(_make_label_ui("Maisons  : "))
	_spin_houses = _make_spinbox(0, 4, 1)
	hbox_houses.add_child(_spin_houses)

	var hbox_owner := HBoxContainer.new()
	vbox.add_child(hbox_owner)
	hbox_owner.add_child(_make_label_ui("Joueur   : "))
	_spin_owner = _make_spinbox(0, 3, 0)
	hbox_owner.add_child(_spin_owner)

	var btn_house := Button.new()
	btn_house.text       = "🏠 Construire maisons"
	btn_house.focus_mode = Control.FOCUS_NONE
	btn_house.pressed.connect(func():
		place_buildings(int(_spin_property.value), int(_spin_houses.value), false, int(_spin_owner.value))
	)
	vbox.add_child(btn_house)

	var btn_hotel := Button.new()
	btn_hotel.text       = "🏨 Construire hôtel"
	btn_hotel.focus_mode = Control.FOCUS_NONE
	btn_hotel.pressed.connect(func():
		place_buildings(int(_spin_property.value), 0, true, int(_spin_owner.value))
	)
	vbox.add_child(btn_hotel)

	# ── Highlight propriété ──
	vbox.add_child(_make_separator("── Propriété test ──"))

	var hbox_hl := HBoxContainer.new()
	vbox.add_child(hbox_hl)
	hbox_hl.add_child(_make_label_ui("Case : "))
	var spin_hl := _make_spinbox(0, 39, 1)
	hbox_hl.add_child(spin_hl)

	var hbox_hl_owner := HBoxContainer.new()
	vbox.add_child(hbox_hl_owner)
	hbox_hl_owner.add_child(_make_label_ui("Joueur : "))
	var spin_hl_owner := _make_spinbox(0, 3, 0)
	hbox_hl_owner.add_child(spin_hl_owner)

	var btn_hl := Button.new()
	btn_hl.text       = "💡 Colorier case"
	btn_hl.focus_mode = Control.FOCUS_NONE
	btn_hl.pressed.connect(func(): highlight_property(int(spin_hl.value), int(spin_hl_owner.value)))
	vbox.add_child(btn_hl)

	var btn_hl_clear := Button.new()
	btn_hl_clear.text       = "🚫 Effacer couleur"
	btn_hl_clear.focus_mode = Control.FOCUS_NONE
	btn_hl_clear.pressed.connect(func(): clear_property_highlight(int(spin_hl.value)))
	vbox.add_child(btn_hl_clear)

	# ── GO ──
	vbox.add_child(_make_separator("── GO test ──"))

	var btn_go_fx := Button.new()
	btn_go_fx.text       = "⭐ Test GO"
	btn_go_fx.focus_mode = Control.FOCUS_NONE
	btn_go_fx.pressed.connect(func(): play_go_animation(true))
	vbox.add_child(btn_go_fx)

	# ── Prison ──
	vbox.add_child(_make_separator("── Prison test ──"))

	var btn_prison := Button.new()
	btn_prison.text       = "🚔 Test Prison"
	btn_prison.focus_mode = Control.FOCUS_NONE
	btn_prison.pressed.connect(func(): play_prison_animation())
	vbox.add_child(btn_prison)

	var btn_remove_cage := Button.new()
	btn_remove_cage.text       = "🔓 Sortir de prison"
	btn_remove_cage.focus_mode = Control.FOCUS_NONE
	btn_remove_cage.pressed.connect(func(): remove_prison_cage())
	vbox.add_child(btn_remove_cage)

	var btn_clear := Button.new()
	btn_clear.text       = "🗑  Effacer case"
	btn_clear.focus_mode = Control.FOCUS_NONE
	btn_clear.pressed.connect(func(): clear_buildings(int(_spin_property.value)))
	vbox.add_child(btn_clear)


func _make_separator(txt: String) -> Label:
	var l := Label.new(); l.text = txt; return l

func _make_label_ui(txt: String) -> Label:
	var l := Label.new(); l.text = txt; return l

func _make_spinbox(mn: int, mx: int, val: int) -> SpinBox:
	var s := SpinBox.new()
	s.min_value = mn; s.max_value = mx; s.value = val
	return s

func _input(event: InputEvent) -> void:
	if event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		var cam = $Camera3D
		var ray_origin = cam.project_ray_origin(event.position)
		var ray_dir    = cam.project_ray_normal(event.position)
		if ray_dir.y != 0:
			var t = (4.5 - ray_origin.y) / ray_dir.y
			if t > 0:
				var hit = ray_origin + ray_dir * t
				print("📍 X=%.3f  Z=%.3f" % [hit.x, hit.z])
