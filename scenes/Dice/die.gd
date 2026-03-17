extends AnimatedSprite2D
@onready var target_position = position
func start_rolling():
	# 1. On place le dé plus haut que sa position cible (ex: 200 pixels plus haut)
	position = target_position + Vector2(0, -200)
	# On le rend invisible/transparent pour un fondu (optionnel)
	modulate.a = 0
	show()
	
	# 2. On lance l'animation visuelle
	play("rolling")
	
	# 3. Création de l'animation de chute (Tween)
	var tween = create_tween().set_parallel(true)
	
	# Mouvement vers le bas avec un effet de rebond à l'arrivée
	tween.tween_property(self, "position", target_position, 0.5)\
		.set_trans(Tween.TRANS_BOUNCE).set_ease(Tween.EASE_OUT)
	
	# Apparition en fondu
	tween.tween_property(self, "modulate:a", 1.0, 0.2)
func stop_on_value(value: int):
	stop()
	# On change d'animation pour passer aux faces fixes
	animation = "static"
	# On affiche la frame correspondant au chiffre (Frame 0 = Face 1)
	frame = value - 1
