extends AnimatedSprite2D
@onready var target_position = position
func start_rolling():
	# 1. On place le dé plus haut que sa position cible (ex: 200 pixels plus haut)
	position = target_position + Vector2(0, -200)
	# On le rend invisible/transparent pour un fondu (optionnel)
	modulate.a = 0
	rotation = 0.0
	scale = Vector2(1.0, 1.0)
	show()

	# 2. On lance l'animation visuelle
	play("rolling")

	# 3. Chute + fondu
	var tween = create_tween().set_parallel(true)
	tween.tween_property(self, "position", target_position, 0.5)\
		.set_trans(Tween.TRANS_BOUNCE).set_ease(Tween.EASE_OUT)
	tween.tween_property(self, "modulate:a", 1.0, 0.2)

	# 4. Wobble de rotation pendant le roulement
	var wobble = create_tween().set_loops(4)
	wobble.tween_property(self, "rotation_degrees",  18.0, 0.10).set_trans(Tween.TRANS_SINE)
	wobble.tween_property(self, "rotation_degrees", -18.0, 0.10).set_trans(Tween.TRANS_SINE)
	wobble.tween_property(self, "rotation_degrees",   0.0, 0.08).set_trans(Tween.TRANS_SINE)

func stop_on_value(value: int):
	stop()
	# On change d'animation pour passer aux faces fixes
	animation = "static"
	# On affiche la frame correspondant au chiffre (Frame 0 = Face 1)
	frame = value - 1
	rotation = 0.0
	# Rebond d'atterrissage
	var bounce = create_tween().set_trans(Tween.TRANS_BACK).set_ease(Tween.EASE_OUT)
	bounce.tween_property(self, "scale", Vector2(1.3, 1.3), 0.10)
	bounce.tween_property(self, "scale", Vector2(1.0, 1.0), 0.18)
