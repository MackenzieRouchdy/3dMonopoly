extends Node

# Paramètres configurables (tu peux les modifier dans l'inspecteur de la scène)
@export var money_duration: float = 0.65
@export var punch_scale: float = 1.38
@export var gain_color: Color = Color(0.3, 1.0, 0.4)
@export var loss_color: Color = Color(1.0, 0.35, 0.35)



var floating_container: CanvasLayer

func _ready():
	floating_container = CanvasLayer.new()
	floating_container.layer = 200
	add_child(floating_container)

# ====================== ANIMATION SUR LABEL ======================
func animate_label(label: Label, delta: int) -> void:
	if not label or delta == 0:
		return
	
	var is_gain = delta > 0
	var start_value := int(label.text)
	var target_value := start_value + delta
	
	# Comptage fluide du nombre
	var count_tween = label.create_tween()
	count_tween.tween_method(
		func(v: float): label.text = str(int(round(v) + " M")),
		float(start_value),
		float(target_value),
		money_duration
	)
	
	# Animation "punch" (grossit puis revient)
	var original_scale = label.scale
	var punch = label.create_tween().set_parallel(true)
	punch.tween_property(label, "scale", Vector2.ONE * punch_scale, 0.13)\
		.set_trans(Tween.TRANS_BACK).set_ease(Tween.EASE_OUT)
	punch.tween_property(label, "scale", original_scale, 0.38)\
		.set_delay(0.13).set_trans(Tween.TRANS_BACK).set_ease(Tween.EASE_IN)
	
	# Couleur temporaire (vert ou rouge)
	label.add_theme_color_override("font_color", gain_color if is_gain else loss_color)
	
	# Retour à la couleur normale
	var color_tween = label.create_tween()
	color_tween.tween_interval(0.35 + 0.9)  # attendre la durée totale
	color_tween.tween_callback(func():
		label.remove_theme_color_override("font_color")
)
# ====================== FLOATING TEXT ======================
func spawn_floating_money(amount: int, screen_position: Vector2, duration: float = 1.4) -> void:
	if not floating_container:
		return
	
	var floating_scene = preload("res://scenes/PopUp/floating_money.tscn")
	var instance: Control = floating_scene.instantiate()
	
	floating_container.add_child(instance)
	instance.global_position = screen_position
	instance.show_value(amount, duration)
