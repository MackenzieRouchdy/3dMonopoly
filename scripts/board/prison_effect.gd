# prison_effect.gd
# Orchestre l'animation "Allez en prison" :
#   1. Sirènes bleu/rouge autour du pion (lumières 3D)
#   2. Téléportation vers la case prison
#   3. Cage qui tombe sur le pion
#
# Usage depuis sandbox_board.gd :
#   _prison_effect.play(pion_pos, prison_pos)
#   # await si tu veux attendre la fin
#   await _prison_effect.finished
#
# Pour supprimer la cage quand le joueur sort de prison :
#   _prison_effect.remove_cage()

extends Node3D

signal finished

# ── Paramètres ──────────────────────────────────────────────────────────────
@export var siren_duration   : float = 2.0   ## Durée du flash sirène
@export var siren_flash_rate : float = 0.12  ## Vitesse du flash (secondes)
@export var cage_fall_height : float = 4.0   ## Hauteur de départ de la cage
@export var cage_fall_dur    : float = 0.7   ## Durée de la chute de la cage

# ── État ─────────────────────────────────────────────────────────────────────
var _cage_node   : Node3D = null
var _light_blue  : OmniLight3D = null
var _light_red   : OmniLight3D = null
var _siren_timer : float = 0.0
var _siren_active : bool = false
var _flash_timer  : float = 0.0
var _blue_on      : bool = true


# ── Cycle de vie ─────────────────────────────────────────────────────────────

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

## Lance l'animation complète.
## [param pawn_node]   : le Node3D du pion (PawnController)
## [param prison_pos]  : position 3D de la case prison (square_positions[10])
func play(pawn_node: Node3D, prison_pos: Vector3) -> void:
	# 1. Sirènes autour de la position actuelle du pion
	_start_siren(pawn_node.global_position)

	# 2. Attendre un peu avant de téléporter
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

	finished.emit()

## Supprime la cage (quand le joueur sort de prison).
func remove_cage() -> void:
	if _cage_node and is_instance_valid(_cage_node):
		# Animation de disparition
		var tw := create_tween().set_trans(Tween.TRANS_BACK).set_ease(Tween.EASE_IN)
		tw.tween_property(_cage_node, "scale", Vector3(1.2, 0.01, 1.2), 0.4)
		await tw.finished
		_cage_node.queue_free()
		_cage_node = null


# ══════════════════════════ Fonctions privées ══════════════════════════════════

func _start_siren(pos: Vector3) -> void:
	# Lumière bleue
	_light_blue = OmniLight3D.new()
	_light_blue.light_color   = Color(0.1, 0.3, 1.0)
	_light_blue.light_energy  = 8.0
	_light_blue.omni_range    = 5.0
	_light_blue.global_position = pos + Vector3(-0.5, 1.5, 0)
	add_child(_light_blue)

	# Lumière rouge
	_light_red = OmniLight3D.new()
	_light_red.light_color   = Color(1.0, 0.1, 0.1)
	_light_red.light_energy  = 8.0
	_light_red.omni_range    = 5.0
	_light_red.global_position = pos + Vector3(0.5, 1.5, 0)
	_light_red.visible = false
	add_child(_light_red)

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

func _spawn_cage(pos: Vector3) -> void:
	_cage_node = Node3D.new()
	_cage_node.global_position = pos
	add_child(_cage_node)

	# Construire la cage avec des barreaux (BoxMesh)
	# 4 barreaux verticaux aux coins + toit + sol
	var bar_mat := StandardMaterial3D.new()
	bar_mat.albedo_color = Color(0.3, 0.3, 0.3)
	bar_mat.metallic     = 0.8
	bar_mat.roughness    = 0.3

	var cage_size  := 0.55  # rayon de la cage
	var bar_radius := 0.03
	var bar_height := 0.7

	# 4 barreaux verticaux aux coins
	var corners := [
		Vector3(-cage_size, bar_height * 0.5,  cage_size),
		Vector3( cage_size, bar_height * 0.5,  cage_size),
		Vector3(-cage_size, bar_height * 0.5, -cage_size),
		Vector3( cage_size, bar_height * 0.5, -cage_size),
	]
	# 4 barreaux milieux des faces
	var mids := [
		Vector3(0,          bar_height * 0.5,  cage_size),
		Vector3(0,          bar_height * 0.5, -cage_size),
		Vector3(-cage_size, bar_height * 0.5,  0),
		Vector3( cage_size, bar_height * 0.5,  0),
	]

	for p in corners + mids:
		_add_bar(_cage_node, p, Vector3(bar_radius * 2, bar_height, bar_radius * 2), bar_mat)

	# Toit
	_add_bar(_cage_node, Vector3(0, bar_height, 0), Vector3(cage_size * 2 + bar_radius, bar_radius * 2, cage_size * 2 + bar_radius), bar_mat)

	# Sol (fin, juste pour l'effet visuel)
	_add_bar(_cage_node, Vector3(0, 0, 0), Vector3(cage_size * 2 + bar_radius, bar_radius, cage_size * 2 + bar_radius), bar_mat)

	# Animation de chute depuis le haut
	var start_y := pos.y + cage_fall_height
	_cage_node.global_position = Vector3(pos.x, start_y, pos.z)

	var tw := create_tween().set_trans(Tween.TRANS_BOUNCE).set_ease(Tween.EASE_OUT)
	tw.tween_property(_cage_node, "global_position", pos, cage_fall_dur)

func _add_bar(parent: Node3D, local_pos: Vector3, size: Vector3, mat: StandardMaterial3D) -> void:
	var mi   := MeshInstance3D.new()
	var mesh := BoxMesh.new()
	mesh.size              = size
	mi.mesh                = mesh
	mi.material_override   = mat
	mi.position            = local_pos
	parent.add_child(mi)
