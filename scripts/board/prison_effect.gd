# prison_effect.gd
extends Node3D

signal finished

@export var siren_duration   : float = 3.0
@export var siren_flash_rate : float = 0.12
@export var cage_fall_height : float = 4.0
@export var cage_fall_dur    : float = 0.7

var _cage_node    : Node3D = null
var _light_blue   : OmniLight3D = null
var _light_red    : OmniLight3D = null
var _siren_timer  : float = 0.0
var _siren_active : bool  = false
var _flash_timer  : float = 0.0
var _blue_on      : bool  = true


func _process(delta: float) -> void:
	if not _siren_active:
		return

	_siren_timer -= delta
	_flash_timer  -= delta

	if _flash_timer <= 0.0:
		_flash_timer = siren_flash_rate
		_blue_on = not _blue_on
		if _light_blue and _light_red:
			_light_blue.visible = _blue_on
			_light_red.visible  = not _blue_on

	if _siren_timer <= 0.0:
		_stop_siren()


# ══════════════════════════════ API publique ══════════════════════════════════

func play(pawn_node: Node3D, prison_pos: Vector3) -> void:
	# 1. Sirènes autour du pion
	_start_siren(pawn_node.global_position)

	# 2. Attendre avant de téléporter
	await get_tree().create_timer(siren_duration * 0.6).timeout

	# 3. Téléporter le pion
	pawn_node.global_position = prison_pos
	pawn_node.current_square  = 10

	# 4. Déplacer les lumières sur la case prison
	if _light_blue and _light_red:
		_light_blue.global_position = prison_pos + Vector3(-0.5, 1.5, 0)
		_light_red.global_position  = prison_pos + Vector3( 0.5, 1.5, 0)

	# 5. Attendre la fin des sirènes
	await get_tree().create_timer(siren_duration * 0.4).timeout

	# 6. Faire tomber la cage
	_spawn_cage(prison_pos)
	await get_tree().create_timer(cage_fall_dur + 0.3).timeout

	# 7. Supprimer la cage après 3 secondes
	await get_tree().create_timer(3.0).timeout
	remove_cage()

	finished.emit()

func remove_cage() -> void:
	if _cage_node and is_instance_valid(_cage_node):
		var tw := create_tween().set_trans(Tween.TRANS_BACK).set_ease(Tween.EASE_IN)
		tw.tween_property(_cage_node, "scale", Vector3(1.2, 0.01, 1.2), 0.4)
		await tw.finished
		_cage_node.queue_free()
		_cage_node = null


# ══════════════════════════ Fonctions privées ══════════════════════════════════

func _start_siren(pos: Vector3) -> void:
	_light_blue = OmniLight3D.new()
	_light_blue.light_color     = Color(0.1, 0.3, 1.0)
	_light_blue.light_energy    = 8.0
	_light_blue.omni_range      = 5.0
	_light_blue.global_position = pos + Vector3(-0.5, 1.5, 0)
	add_child(_light_blue)

	_light_red = OmniLight3D.new()
	_light_red.light_color     = Color(1.0, 0.1, 0.1)
	_light_red.light_energy    = 8.0
	_light_red.omni_range      = 5.0
	_light_red.global_position = pos + Vector3(0.5, 1.5, 0)
	_light_red.visible         = false
	add_child(_light_red)

	# Son de sirène (si le fichier existe)
	if ResourceLoader.exists("res://ressource/sounds/siren.ogg"):
		var audio := AudioStreamPlayer3D.new()
		audio.stream    = load("res://ressource/sounds/siren.ogg")
		audio.autoplay  = true
		audio.max_db    = 6.0
		audio.unit_size = 5.0
		add_child(audio)

	_siren_timer  = siren_duration
	_flash_timer  = siren_flash_rate
	_siren_active = true
	_blue_on      = true

func _stop_siren() -> void:
	_siren_active = false
	if _light_blue:
		_light_blue.queue_free()
		_light_blue = null
	if _light_red:
		_light_red.queue_free()
		_light_red = null
	for child in get_children():
		if child is AudioStreamPlayer3D:
			child.queue_free()

func _spawn_cage(pos: Vector3) -> void:
	_cage_node = Node3D.new()
	_cage_node.global_position = pos
	add_child(_cage_node)

	var bar_mat := StandardMaterial3D.new()
	bar_mat.albedo_color = Color(0.3, 0.3, 0.3)
	bar_mat.metallic     = 0.8
	bar_mat.roughness    = 0.3

	var cage_size  := 0.55
	var bar_radius := 0.03
	var bar_height := 0.7

	var corners := [
		Vector3(-cage_size, bar_height * 0.5,  cage_size),
		Vector3( cage_size, bar_height * 0.5,  cage_size),
		Vector3(-cage_size, bar_height * 0.5, -cage_size),
		Vector3( cage_size, bar_height * 0.5, -cage_size),
	]
	var mids := [
		Vector3(0,          bar_height * 0.5,  cage_size),
		Vector3(0,          bar_height * 0.5, -cage_size),
		Vector3(-cage_size, bar_height * 0.5,  0),
		Vector3( cage_size, bar_height * 0.5,  0),
	]

	for p in corners + mids:
		_add_bar(_cage_node, p, Vector3(bar_radius * 2, bar_height, bar_radius * 2), bar_mat)

	_add_bar(_cage_node, Vector3(0, bar_height, 0),
		Vector3(cage_size * 2 + bar_radius, bar_radius * 2, cage_size * 2 + bar_radius), bar_mat)
	_add_bar(_cage_node, Vector3(0, 0, 0),
		Vector3(cage_size * 2 + bar_radius, bar_radius, cage_size * 2 + bar_radius), bar_mat)

	# Animation de chute
	var start_pos := Vector3(pos.x, pos.y + cage_fall_height, pos.z)
	_cage_node.global_position = start_pos

	var tw := create_tween().set_trans(Tween.TRANS_BOUNCE).set_ease(Tween.EASE_OUT)
	tw.tween_property(_cage_node, "global_position", pos, cage_fall_dur)

func _add_bar(parent: Node3D, local_pos: Vector3, size: Vector3, mat: StandardMaterial3D) -> void:
	var mi   := MeshInstance3D.new()
	var mesh := BoxMesh.new()
	mesh.size            = size
	mi.mesh              = mesh
	mi.material_override = mat
	mi.position          = local_pos
	parent.add_child(mi)
