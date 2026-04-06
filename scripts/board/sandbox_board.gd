# sandbox_board.gd
extends Node3D

# ── Références scene ────────────────────────────────────────────────────────
@onready var _camera          = $Camera3D
@onready var _building_manager = $BuildingManager

# ── Ressources ──────────────────────────────────────────────────────────────
const PION_SCENE : PackedScene = preload("res://design_raw/3d_models/Pion1/Pion1.tscn")
const PAWN_SCRIPT               = preload("res://scripts/board/pawn_controller.gd")

# ── Données plateau ─────────────────────────────────────────────────────────
var square_positions : Array[Vector3] = []

# ── Pion ────────────────────────────────────────────────────────────────────
var _pawn = null

# ── UI interne ─────────────────────────────────────────────────────────────
var _spin_from     : SpinBox = null
var _spin_to       : SpinBox = null
var _spin_property : SpinBox = null
var _spin_houses   : SpinBox = null
var _spin_owner    : SpinBox = null


# ════════════════════════════ Cycle de vie ═════════════════════════════════

func _ready() -> void:
	load_map(Global.current_map_name)
	setup_square_positions()
	_building_manager.init(square_positions)
	_spawn_pion()
	_build_debug_ui()


# ════════════════════════════ Carte ═══════════════════════════════════════

func load_map(map_name: String) -> void:
	var path     := "res://assets/models/board/" + map_name + ".tscn"
	var resource := load(path) as PackedScene
	if resource:
		add_child(resource.instantiate())
	else:
		push_warning("sandbox_board : carte introuvable : " + path)


# ════════════════════════════ Positions des cases ══════════════════════════

func setup_square_positions() -> void:
	var board_size     := 9.0
	var square_spacing := board_size / 10.0
	var offset         := board_size / 2.0
	var ox             := 3.47
	var oz             := 0.6

	for i in range(11):
		square_positions.append(Vector3(offset - i * square_spacing + ox, 3.6, offset + oz))
	for i in range(1, 10):
		square_positions.append(Vector3(-offset + ox, 3.6, offset - i * square_spacing + oz))
	for i in range(11):
		square_positions.append(Vector3(-offset + i * square_spacing + ox, 3.6, -offset + oz))
	for i in range(1, 10):
		square_positions.append(Vector3(offset + ox, 3.6, -offset + i * square_spacing + oz))

func get_square_position(square_id: int) -> Vector3:
	if square_id >= 0 and square_id < square_positions.size():
		return square_positions[square_id]
	return Vector3.ZERO

func get_square_side(square_id: int) -> int:
	if square_id <= 10: return 0
	if square_id <= 19: return 1
	if square_id <= 30: return 2
	return 3


# ════════════════════════════ Pion ══════════════════════════════════════════

func _spawn_pion() -> void:
	var wrapper := Node3D.new()
	wrapper.set_script(PAWN_SCRIPT)
	wrapper.name = "Pion"
	add_child(wrapper)

	var mesh := PION_SCENE.instantiate()
	wrapper.add_child(mesh)
	mesh.scale = Vector3(0.3, 0.3, 0.3)

	_pawn = wrapper as PawnController
	_pawn.init(square_positions)
	_pawn.teleport_to(0)

	_pawn.step_reached.connect(_on_pion_step)
	_pawn.movement_finished.connect(_on_pion_finished)

	print("✅ Pion spawné à la case 0 : ", square_positions[0])
	print("Position globale du pion : ", _pawn.global_position)



# ════════════════════════════ API publique ═════════════════════════════════

func camera_vue_globale() -> void:
	_camera.set_global_view()
	print("📷 Vue globale")

func move_pion(from_sq: int, to_sq: int) -> void:
	print("🎲 Déplacement pion : case %d → case %d" % [from_sq, to_sq])
	_camera.focus_on_square(square_positions[from_sq], get_square_side(from_sq))
	await _pawn.move_to(from_sq, to_sq)

## Appelable depuis GameScene.gd :
##   get_node("SandboxBoard").place_buildings(property_id, nb_houses, has_hotel, owner_id)
func place_buildings(property_id: int, nb_houses: int, has_hotel: bool, owner_client_id: int) -> void:
	_building_manager.update_buildings(property_id, nb_houses, has_hotel, owner_client_id)

func clear_buildings(property_id: int) -> void:
	_building_manager.clear_property(property_id)


# ════════════════════════════ Handlers signaux pion ═══════════════════════

func _on_pion_step(sq: int) -> void:
	_camera.focus_on_square(square_positions[sq], get_square_side(sq))

func _on_pion_finished(sq: int) -> void:
	print("✅ Pion arrivé à la case %d" % sq)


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

	# ── Vue globale ──
	var btn_global := Button.new()
	btn_global.text       = "🌍 Vue globale"
	btn_global.focus_mode = Control.FOCUS_NONE
	btn_global.pressed.connect(func(): camera_vue_globale())
	vbox.add_child(btn_global)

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
	btn_move.pressed.connect(func(): move_pion(int(_spin_from.value), int(_spin_to.value)))
	vbox.add_child(btn_move)

	# ── Construire bâtiment ──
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

	var btn_clear := Button.new()
	btn_clear.text       = "🗑  Effacer case"
	btn_clear.focus_mode = Control.FOCUS_NONE
	btn_clear.pressed.connect(func():
		clear_buildings(int(_spin_property.value))
	)
	vbox.add_child(btn_clear)


# ── Helpers UI ──────────────────────────────────────────────────────────────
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
			var t = (3.6 - ray_origin.y) / ray_dir.y
			if t > 0:
				var hit = ray_origin + ray_dir * t
				print("📍 X=%.3f  Z=%.3f" % [hit.x, hit.z])
	
