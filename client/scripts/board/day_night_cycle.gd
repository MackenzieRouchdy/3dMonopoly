# day_night_cycle.gd
# Gère le cycle jour/nuit du plateau.
# Chaque 5 tours, la lumière et le ciel transitionnent progressivement.
#
# Usage depuis sandbox_board.gd :
#   _day_night.init($DirectionalLight3D, $WorldEnvironment)
#   _day_night.on_turn_end()  ← appelé à chaque fin de tour

extends Node

signal cycle_changed(is_night: bool)

# ── Paramètres ───────────────────────────────────────────────────────────────
@export var turns_per_cycle  : int   = 5      ## Nombre de tours entre chaque transition
@export var transition_dur   : float = 3.0    ## Durée de la transition jour↔nuit (secondes)
@export var day_energy       : float = 1.2    ## Intensité soleil le jour
@export var night_energy     : float = 0.15   ## Intensité lune la nuit
@export var day_angle        : float = -45.0  ## Angle X du soleil (jour)
@export var night_angle      : float = -170.0 ## Angle X de la lune (nuit)

# Couleurs lumière directionnelle
const DAY_COLOR   : Color = Color(1.00, 0.95, 0.85)   # Blanc chaud
const SUNSET_COLOR: Color = Color(1.00, 0.55, 0.20)   # Orange coucher de soleil
const NIGHT_COLOR : Color = Color(0.25, 0.30, 0.55)   # Bleu nuit

# ── État ─────────────────────────────────────────────────────────────────────
var _dir_light        : DirectionalLight3D = null
var _environment      : WorldEnvironment   = null
var _turn_counter     : int   = 0
var _is_night         : bool  = false
var _house_lights     : Array = []   # OmniLight3D dans les maisons


# ════════════════════════════ API publique ════════════════════════════════════

func init(dir_light: DirectionalLight3D, env: WorldEnvironment) -> void:
	_dir_light   = dir_light
	_environment = env
	_apply_day_instant()

## Appelé à chaque fin de tour (depuis GameScene ou sandbox_board)
func on_turn_end() -> void:
	_turn_counter += 1
	if _turn_counter >= turns_per_cycle:
		_turn_counter = 0
		if _is_night:
			await _transition_to_day()
		else:
			await _transition_to_night()

## Enregistre une lumière de maison pour l'activer la nuit
func register_house_light(light: OmniLight3D) -> void:
	_house_lights.append(light)
	light.visible = _is_night

## Supprime une lumière de maison (quand maison détruite)
func unregister_house_light(light: OmniLight3D) -> void:
	_house_lights.erase(light)


# ════════════════════════════ Transitions ════════════════════════════════════

func _transition_to_night() -> void:
	_is_night = true
	cycle_changed.emit(true)

	if _dir_light == null:
		return

	# Phase 1 : coucher de soleil (couleur orange)
	var tw1 := create_tween().set_parallel(true)
	tw1.tween_property(_dir_light, "light_color",
		SUNSET_COLOR, transition_dur * 0.4)\
		.set_trans(Tween.TRANS_SINE)
	await tw1.finished

	# Phase 2 : nuit complète + rotation de la lumière
	var tw2 := create_tween().set_parallel(true)
	tw2.tween_property(_dir_light, "light_color",
		NIGHT_COLOR, transition_dur * 0.6)\
		.set_trans(Tween.TRANS_SINE)
	tw2.tween_property(_dir_light, "light_energy",
		night_energy, transition_dur * 0.6)\
		.set_trans(Tween.TRANS_SINE)
	tw2.tween_property(_dir_light, "rotation_degrees:x",
		night_angle, transition_dur * 0.6)\
		.set_trans(Tween.TRANS_SINE)
	await tw2.finished

	# Allumer les lumières des maisons
	_set_house_lights(true)

func _transition_to_day() -> void:
	_is_night = false
	cycle_changed.emit(false)

	if _dir_light == null:
		return

	# Éteindre les lumières des maisons
	_set_house_lights(false)

	# Lever du soleil
	var tw := create_tween().set_parallel(true)
	tw.tween_property(_dir_light, "light_color",
		DAY_COLOR, transition_dur)\
		.set_trans(Tween.TRANS_SINE)
	tw.tween_property(_dir_light, "light_energy",
		day_energy, transition_dur)\
		.set_trans(Tween.TRANS_SINE)
	tw.tween_property(_dir_light, "rotation_degrees:x",
		day_angle, transition_dur)\
		.set_trans(Tween.TRANS_SINE)
	await tw.finished

func _apply_day_instant() -> void:
	if _dir_light == null:
		return
	_dir_light.light_color           = DAY_COLOR
	_dir_light.light_energy          = day_energy
	_dir_light.rotation_degrees.x    = day_angle

func _set_house_lights(on: bool) -> void:
	for light in _house_lights:
		if is_instance_valid(light):
			light.visible = on
