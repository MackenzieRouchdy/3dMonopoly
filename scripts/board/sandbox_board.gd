# sandbox_board.gd 
# Orchestre :
#   • chargement de la carte
#   • calcul des positions des 40 cases
#   • spawn du pion 3D (Pion1.tscn) avec PawnController
#   • caméra (BoardCamera) — vue globale / suivi pion
#   • UI de test : bouton "Vue globale" + dialog départ/arrivée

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

## Remplit square_positions[0..39] avec les coordonnées 3D de chaque case.
## Sens monopoly standard : 0(départ)→10(visite)→20(parc)→30(prison)→39→0
func setup_square_positions() -> void:
	var board_size      := 10.0
	var square_spacing  := board_size / 10.0
	var offset          := board_size / 2.0
	var ox              := 0.6   # décalage cosmétique X
	var oz              := 0.6   # décalage cosmétique Z

	# Côté BAS   (cases  0–10)  : Z ≈ -4.4, X décroît
	for i in range(11):
		square_positions.append(Vector3(offset - i * square_spacing + ox, 0.0, -offset + oz))
	# Côté GAUCHE (cases 11–19) : X ≈ -4.4, Z croît
	for i in range(1, 10):
		square_positions.append(Vector3(-offset + ox, 0.0, -offset + i * square_spacing + oz))
	# Côté HAUT  (cases 20–30)  : Z ≈ +5.6, X croît
	for i in range(11):
		square_positions.append(Vector3(-offset + i * square_spacing + ox, 0.0, offset + oz))
	# Côté DROIT (cases 31–39)  : X ≈ +5.6, Z décroît
	for i in range(1, 10):
		square_positions.append(Vector3(offset + ox, 0.0, offset - i * square_spacing + oz))

## Retourne la position 3D d'une case (utilisable de l'extérieur, ex: GameScene).
func get_square_position(square_id: int) -> Vector3:
	if square_id >= 0 and square_id < square_positions.size():
		return square_positions[square_id]
	return Vector3.ZERO

## Retourne le côté du plateau d'une case (pour orienter la caméra).
## 0=Bas  1=Gauche  2=Haut  3=Droite
func get_square_side(square_id: int) -> int:
	if square_id <= 10: return 0
	if square_id <= 19: return 1
	if square_id <= 30: return 2
	return 3


# ════════════════════════════ Pion ══════════════════════════════════════════

func _spawn_pion() -> void:
	# 1. Créer un wrapper Node3D avec le script PawnController
	var wrapper := Node3D.new()
	wrapper.set_script(PAWN_SCRIPT)
	wrapper.name = "Pion"
	add_child(wrapper)                    # _ready() du script appelé ici

	# 2. Ajouter le mesh visuel (Pion1.tscn) comme enfant
	var mesh := PION_SCENE.instantiate()
	wrapper.add_child(mesh)

	# 3. Initialiser et connecter
	_pawn = wrapper as PawnController
	_pawn.init(square_positions)
	_pawn.teleport_to(0)

	_pawn.step_reached.connect(_on_pion_step)
	_pawn.movement_finished.connect(_on_pion_finished)

	print("✅ Pion spawné à la case 0 : ", square_positions[0])


func _spawn_square_labels() -> void:
	for sq in range(40):
		var data = GameData.PROPERTIES.get(sq, null)
		if data == null:
			continue

		var label := Label3D.new()
		label.text                 = data["name"]
		label.font_size            = 24
		label.modulate             = Color(0.05, 0.05, 0.05)
		label.outline_size         = 0
		label.billboard            = BaseMaterial3D.BILLBOARD_DISABLED
		label.pixel_size           = 0.005
		label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
		label.autowrap_mode        = TextServer.AUTOWRAP_WORD
		label.width                = 100
		label.position             = square_positions[sq] + Vector3(0, 3.6, 0)

		var side = get_square_side(sq)
		match side:
			0: label.rotation_degrees = Vector3(-90, 180,   0)  # Bas   → lisible depuis sud
			1: label.rotation_degrees = Vector3(-90,  -90,   0)  # Gauche→ lisible depuis ouest
			2: label.rotation_degrees = Vector3(-90,   0,   0)  # Haut  → lisible depuis nord
			3: label.rotation_degrees = Vector3(-90, 90,   0)  # Droite→ lisible depuis est
			
			0: label.rotation_degrees = Vector3(-90, 180,   0)
			1: label.rotation_degrees = Vector3(-90,  -90,  0)
			2: label.rotation_degrees = Vector3(-90,   0,   0)
			3: label.rotation_degrees = Vector3(-90,  90,   0)

		# Coins — inclinaison 45° entre les deux côtés
		if sq == 0:
			label.rotation_degrees = Vector3(-90, 135, 0)
			label.position += Vector3(-0.3, 0, 0.3)
		if sq == 10:
			label.rotation_degrees = Vector3(-90, -135, 0)
			label.position += Vector3(0.3, 0, 0.3)
		if sq == 20:
			label.rotation_degrees = Vector3(-90, -45, 0)
			label.position += Vector3(0.3, 0, -0.3)
		if sq == 30:
			label.rotation_degrees = Vector3(-90, 45, 0)
			label.position += Vector3(-0.3, 0, -0.3)

		add_child(label)
			

		

# ════════════════════════════ API publique ═════════════════════════════════

## Bascule en vue globale (bird's eye, voit tout le plateau).
func camera_vue_globale() -> void:
	_camera.set_global_view()
	print("📷 Vue globale")

## Déplace le pion de [from_sq] à [to_sq] et suit avec la caméra case par case.
## Await-able : l'appelant peut faire "await board.move_pion(a, b)"
func move_pion(from_sq: int, to_sq: int) -> void:
	print("🎲 Déplacement pion : case %d → case %d" % [from_sq, to_sq])
	# Focus immédiat sur la case de départ
	_camera.focus_on_square(square_positions[from_sq], get_square_side(from_sq))
	# Lance le mouvement (les signaux step_reached mettront la caméra à jour)
	await _pawn.move_to(from_sq, to_sq)


# ════════════════════════════ Handlers signaux pion ═══════════════════════

func _on_pion_step(sq: int) -> void:
	# Recentre la caméra sur la nouvelle case à chaque pas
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

	# --- Bouton Vue Globale ---
	_add_btn(root, "🌍 Vue globale", Vector2(-180, 10), func(): camera_vue_globale())

	# --- Panel Déplacement Pion ---
	var panel := PanelContainer.new()
	panel.position = Vector2(1750, 60)
	root.add_child(panel)

	var vbox := VBoxContainer.new()
	vbox.add_theme_constant_override("separation", 6)
	panel.add_child(vbox)

	var title := Label.new()
	title.text = "── Déplacer le pion ──"
	vbox.add_child(title)

	var hbox_from := HBoxContainer.new()
	vbox.add_child(hbox_from)
	var lbl_from := Label.new(); lbl_from.text = "Départ  : "
	hbox_from.add_child(lbl_from)
	_spin_from = SpinBox.new()
	_spin_from.min_value = 0; _spin_from.max_value = 39; _spin_from.value = 0
	hbox_from.add_child(_spin_from)

	var hbox_to := HBoxContainer.new()
	vbox.add_child(hbox_to)
	var lbl_to := Label.new(); lbl_to.text = "Arrivée : "
	hbox_to.add_child(lbl_to)
	_spin_to = SpinBox.new()
	_spin_to.min_value = 0; _spin_to.max_value = 39; _spin_to.value = 6
	hbox_to.add_child(_spin_to)

	var btn_go := Button.new()
	btn_go.text = "▶  Lancer l'animation"
	btn_go.focus_mode = Control.FOCUS_NONE
	btn_go.pressed.connect(func():
		move_pion(int(_spin_from.value), int(_spin_to.value))
	)
	vbox.add_child(btn_go)

func _add_btn(parent: Control, text: String, pos: Vector2, cb: Callable) -> void:
	var btn := Button.new()
	btn.text         = text
	btn.position     = pos
	btn.size         = Vector2(170, 40)
	btn.anchor_left  = 1.0
	btn.anchor_right = 1.0
	btn.focus_mode   = Control.FOCUS_NONE
	btn.pressed.connect(cb)
	parent.add_child(btn)
# ════════════════════════════ Utilitaires ═════════════════════════════════

func _case_name(sq: int) -> String:
	var names := {0:"Départ", 10:"Visite prison", 20:"Parc gratuit", 30:"Allez en prison"}
	return names.get(sq, "case %d" % sq)
