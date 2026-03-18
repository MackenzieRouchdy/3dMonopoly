extends Control

@onready var card_pivot: Control = $CardPivot
@onready var card_back: Panel = $CardPivot/CardBack
@onready var card_front: Panel = $CardPivot/CardFront
@onready var message_label: Label = $CardPivot/CardFront/FrontBorder/MarginContainer/VBoxContainer/MessageLabel
@onready var title_label: Label = $CardPivot/CardFront/FrontBorder/MarginContainer/VBoxContainer/TitleLabel

func _ready() -> void:
	modulate.a = 0.0
	scale = Vector2(0.1, 0.1)
	card_back.visible = true
	card_front.visible = false
	
	# Pour tester
	show_card("CHANCE", "Avancez jusqu'à la case Départ (collectez 200 M)")

# Fonction publique
func show_card(title: String, message: String) -> void:
	title_label.text = title.to_upper()
	message_label.text = message
	
	var tween = create_tween()
	tween.set_parallel(true)
	tween.tween_property(self, "modulate:a", 1.0, 0.4)
	tween.tween_property(self, "scale", Vector2(1.0, 1.0), 0.5).set_trans(Tween.TRANS_BACK).set_ease(Tween.EASE_OUT)
	
	await tween.finished
	await get_tree().create_timer(0.4).timeout
	
	# Flip
	var flip = create_tween()
	flip.tween_property(card_pivot, "scale:x", -1.0, 0.35).set_trans(Tween.TRANS_SINE)
	flip.tween_callback(func():
		card_back.visible = false
		card_front.visible = true
	)
	flip.tween_property(card_pivot, "scale:x", 1.0, 0.35).set_trans(Tween.TRANS_SINE)
	
	await flip.finished
	
	await get_tree().create_timer(4.0).timeout  # temps de lecture
	
	var fade_out = create_tween()
	fade_out.tween_property(self, "modulate:a", 0.0, 0.4)
	fade_out.tween_property(self, "scale", Vector2(0.8, 0.8), 0.4)
	
	await fade_out.finished
	queue_free()
