# HouseSpawnEffect.gd
extends Node3D

@onready var house_mesh: MeshInstance3D = $HouseMesh
@onready var particles: GPUParticles3D = $GPUParticles3D  # optionnel

@export var bounce_height: float = 0.6
@export var squash_strength: float = 0.7
@export var duration: float = 0.9

func _ready() -> void:
	# Scale de départ très petit
	house_mesh.scale = Vector3(0.01, 0.01, 0.01)
	house_mesh.position.y = 0.0
	
	spawn_with_bounce()


func spawn_with_bounce() -> void:
	var tween = create_tween()
	
	# 1. Apparition explosive avec overshoot
	tween.tween_property(house_mesh, "scale", Vector3(0.18, 0.06, 0.18), 0.35)\
		.set_trans(Tween.TRANS_BACK).set_ease(Tween.EASE_OUT)
	
	tween.tween_property(house_mesh, "position:y", bounce_height, 0.32)\
		.set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
	
	# 2. Écrasement (squash) + descente
	tween.tween_property(house_mesh, "scale", Vector3(0.07 * squash_strength, 0.14, 0.07 * squash_strength), 0.22)\
		.set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_IN)
	
	tween.tween_property(house_mesh, "position:y", 0.0, 0.25)\
		.set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_IN)
	
	# 3. Petit rebond final + stabilisation à la taille exacte 0.1
	tween.tween_property(house_mesh, "scale", Vector3(0.115, 0.085, 0.115), 0.15)\
		.set_trans(Tween.TRANS_QUAD)
	
	tween.tween_property(house_mesh, "scale", Vector3(0.1, 0.1, 0.1), 0.18)\
		.set_trans(Tween.TRANS_QUAD).set_ease(Tween.EASE_OUT)
	
	# Déclenchement des particules au moment de l'impact
	await get_tree().create_timer(0.52).timeout
	if has_node("GPUParticles3D"):
		$GPUParticles3D.emitting = true
