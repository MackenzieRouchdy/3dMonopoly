extends Control

@onready var die1 = $MenuFond/MarginContainer/VBoxContainer/DiceContainer/SlotDe1/Die1
@onready var die2 = $MenuFond/MarginContainer/VBoxContainer/DiceContainer/SlotDe2/Die2
@onready var result_label = $MenuFond/MarginContainer/VBoxContainer/ResultLabel

var is_animating : bool = false

func _ready():
	result_label.text = "Lancement..."
	hide()
		

func run_dice_animation(val1: int, val2: int):
	if is_animating:
		return
	is_animating = true
	result_label.text = "Les dés roulent..."
	
	# Lancement des animations de chute et roll
	die1.start_rolling()
	die2.start_rolling()
	SoundManager.play_dice(val1,val2)
	
	# Attente de la fin de l'animation (ajustée à ton timer de chute)
	await get_tree().create_timer(1.5).timeout
	
	# Arrêt sur les faces finales
	die1.stop_on_value(val1)
	die2.stop_on_value(val2)
	
	# Mise à jour du texte avec le total
	var total = val1 + val2
	result_label.text = "Résultat : " + str(total)
	
	# Optionnel : Faire briller le texte du résultat
	_animate_result_text()
	await get_tree().create_timer(2.0).timeout  # laisse le résultat visible 2s
	hide()
	is_animating = false

func _animate_result_text():
	var tween = create_tween()
	tween.tween_property(result_label, "modulate", Color.YELLOW, 0.2)
	tween.tween_property(result_label, "modulate", Color.WHITE, 0.2)
