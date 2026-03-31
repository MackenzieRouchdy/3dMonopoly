# sandbox_board.gd
extends Node3D

# ── Références scene ────────────────────────────────────────────────────────
@onready var _camera = $Camera3D

# ── Ressources ──────────────────────────────────────────────────────────────
const PION_SCENE : PackedScene = preload("res://design_raw/3d_models/Pion1/Pion1.tscn")
const PAWN_SCRIPT               = preload("res://scripts/board/pawn_controller.gd")

# ── Données plateau ─────────────────────────────────────────────────────────
var square_positions : Array[Vector3] = []

# ── Pion ────────────────────────────────────────────────────────────────────
var _pawn = null

# ── UI interne ─────────────────────────────────────────────────────────────
var _spin_from : SpinBox = null
var _spin_to   : SpinBox = null


# ════════════════════════════ Cycle de vie ═════════════════════════════════

func _ready() -> void:
	load_map(Global.current_map_name)
	setup_square_positions()
	_spawn_pion()
	_spawn_square_labels()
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
	var board_size     := 10.0
	var square_spacing := board_size / 10.0
	var offset         := board_size / 2.0
	var ox             := 0.6
	var oz             := 0.6

	# Bas (0–10) : bas-droite → bas-gauche
	for i in range(11):
		square_positions.append(Vector3(offset - i * square_spacing + ox, 3.6, offset + oz))
	# Gauche (11–19) : bas-gauche → haut-gauche
	for i in range(1, 10):
		square_positions.append(Vector3(-offset + ox, 3.6, offset - i * square_spacing + oz))
	# Haut (20–30) : haut-gauche → haut-droite
	for i in range(11):
		square_positions.append(Vector3(-offset + i * square_spacing + ox, 3.6, -offset + oz))
	# Droite (31–39) : haut-droite → bas-droite
	for i in range(1, 10):
		square_positions.append(Vector3(offset + ox, 3.6, -offset + i * square_spacing + oz))

func get_square_position(square_id: int) -> Vector3:
	if square_id >= 0 and square_id < square_positions.size():
		return square_positions[square_id]
	return Vector3.ZERO

func get_square_side(square_id: int) -> int:
	if square_id <= 10: return 0   # Bas
	if square_id <= 19: return 1   # Gauche
	if square_id <= 30: return 2   # Haut
	return 3                       # Droite


# ════════════════════════════ Pion ══════════════════════════════════════════

func _spawn_pion() -> void:
	var wrapper := Node3D.new()
	wrapper.set_script(PAWN_SCRIPT)
	wrapper.name = "Pion"
	add_child(wrapper)

	var mesh := PION_SCENE.instantiate()
	wrapper.add_child(mesh)

	_pawn = wrapper as PawnController
	_pawn.init(square_positions)
	_pawn.teleport_to(0)

	_pawn.step_reached.connect(_on_pion_step)
	_pawn.movement_finished.connect(_on_pion_finished)

	print("✅ Pion spawné à la case 0 : ", square_positions[0])


# ════════════════════════════ Labels des cases ════════════════════════════

func _make_label(txt: String, fsize: int) -> Label3D:
	var l := Label3D.new()
	l.font                 = load("res://ressource/fonts/Minecraft 2.ttf")
	l.text                 = txt
	l.font_size            = fsize
	l.modulate             = Color(0.05, 0.05, 0.05)
	l.outline_size         = 0
	l.billboard            = BaseMaterial3D.BILLBOARD_DISABLED
	l.pixel_size           = 0.006
	l.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	l.autowrap_mode        = TextServer.AUTOWRAP_WORD
	l.width                = 90
	return l

func _spawn_square_labels() -> void:
	for sq in range(40):
		var data = GameData.PROPERTIES.get(sq, null)
		if data == null:
			continue

		# Coins — pas de label
		if sq == 0 or sq == 10 or sq == 20 or sq == 30:
			continue

		var type  : String  = data.get("type", "")
		var pos   : Vector3 = square_positions[sq]
		var side  : int     = get_square_side(sq)

		var name_txt  : String = data["name"]
		var price_txt : String = ""
		match type:
			"property", "station", "utility":
				price_txt = "%d€" % data.get("price", 0)
			"tax":
				price_txt = "-%d€" % data.get("price", 0)
			"card_chance":
				name_txt  = "Chance"
			"card_community":
				name_txt  = "Caisse"
			"special":
				price_txt = ""

		var label_name  := _make_label(name_txt,  28)
		var label_price := _make_label(price_txt, 24)

		match side:
			0:  # Bas
				label_name.position          = pos + Vector3(0, 0.05, -0.15)
				label_name.rotation_degrees  = Vector3(-90, 0, 0)
				label_price.position         = pos + Vector3(0, 0.05,  0.18)
				label_price.rotation_degrees = Vector3(-90, 0, 0)
			1:  # Gauche
				label_name.position          = pos + Vector3( 0.15, 0.05, 0)
				label_name.rotation_degrees  = Vector3(-90, -90, 0)
				label_price.position         = pos + Vector3(-0.18, 0.05, 0)
				label_price.rotation_degrees = Vector3(-90, -90, 0)
			2:  # Haut
				label_name.position          = pos + Vector3(0, 0.05,  0.15)
				label_name.rotation_degrees  = Vector3(-90, 180, 0)
				label_price.position         = pos + Vector3(0, 0.05, -0.18)
				label_price.rotation_degrees = Vector3(-90, 180, 0)
			3:  # Droite
				label_name.position          = pos + Vector3(-0.15, 0.05, 0)
				label_name.rotation_degrees  = Vector3(-90, 90, 0)
				label_price.position         = pos + Vector3( 0.18, 0.05, 0)
				label_price.rotation_degrees = Vector3(-90, 90, 0)

		add_child(label_name)
		if price_txt != "":
			add_child(label_price)


# ════════════════════════════ API publique ═════════════════════════════════

func camera_vue_globale() -> void:
	_camera.set_global_view()
	print("📷 Vue globale")

func move_pion(from_sq: int, to_sq: int) -> void:
	print("🎲 Déplacement pion : case %d → case %d" % [from_sq, to_sq])
	_camera.focus_on_square(square_positions[from_sq], get_square_side(from_sq))
	await _pawn.move_to(from_sq, to_sq)


# ════════════════════════════ Handlers signaux pion ═══════════════════════

func _on_pion_step(sq: int) -> void:
	_camera.focus_on_square(square_positions[sq], get_square_side(sq))

func _on_pion_finished(sq: int) -> void:
	print("✅ Pion arrivé à la case %d (%s)" % [sq, _case_name(sq)])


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
	vbox.offset_left  = -210.0
	vbox.offset_right = -10.0
	vbox.add_theme_constant_override("separation", 8)
	root.add_child(vbox)

	var btn_global := Button.new()
	btn_global.text       = "🌍 Vue globale"
	btn_global.focus_mode = Control.FOCUS_NONE
	btn_global.pressed.connect(func(): camera_vue_globale())
	vbox.add_child(btn_global)

	var title := Label.new()
	title.text = "── Déplacer le pion ──"
	vbox.add_child(title)

	var hbox_from := HBoxContainer.new()
	vbox.add_child(hbox_from)
	var lbl_from := Label.new()
	lbl_from.text = "Départ  : "
	hbox_from.add_child(lbl_from)
	_spin_from = SpinBox.new()
	_spin_from.min_value = 0
	_spin_from.max_value = 39
	_spin_from.value     = 0
	hbox_from.add_child(_spin_from)

	var hbox_to := HBoxContainer.new()
	vbox.add_child(hbox_to)
	var lbl_to := Label.new()
	lbl_to.text = "Arrivée : "
	hbox_to.add_child(lbl_to)
	_spin_to = SpinBox.new()
	_spin_to.min_value = 0
	_spin_to.max_value = 39
	_spin_to.value     = 6
	hbox_to.add_child(_spin_to)

	var btn_go := Button.new()
	btn_go.text       = "▶  Lancer l'animation"
	btn_go.focus_mode = Control.FOCUS_NONE
	btn_go.pressed.connect(func():
		move_pion(int(_spin_from.value), int(_spin_to.value))
	)
	vbox.add_child(btn_go)


# ════════════════════════════ Utilitaires ═════════════════════════════════

func _case_name(sq: int) -> String:
	var names := {0:"Départ", 10:"Visite prison", 20:"Parc gratuit", 30:"Allez en prison"}
	return names.get(sq, "case %d" % sq)
