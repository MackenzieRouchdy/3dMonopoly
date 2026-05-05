extends Control

@onready var log_list = $"DroitPannel/DroitPannelChild/Historique Action"
# Chargement unique pour garantir la performance et la réactivité [cite: 61, 63, 65]
var custom_font = load("res://ressource/fonts/Minecraft 2.ttf")

const MAX_SUMMARIES = 5

var current_turn_label : RichTextLabel = null
var current_turn_text : String = ""

# Initialisation du log de tour
func start_new_turn_log(player_name: String, roll: int, case_name: String):
	# Suppression du gras [b], utilisation uniquement des couleurs pour la hiérarchie visuelle 
	current_turn_text = "[color=yellow]%s[/color] a fait %d et s'arrête sur [color=aqua]%s[/color]" % [player_name, roll, case_name]
	
	var margin_container = MarginContainer.new()
	margin_container.add_theme_constant_override("margin_left", 5)
	margin_container.add_theme_constant_override("margin_right", 5)
	margin_container.add_theme_constant_override("margin_top", 10)

	margin_container.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	
	current_turn_label = RichTextLabel.new()
	current_turn_label.bbcode_enabled = true
	current_turn_label.fit_content = true
	current_turn_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	
	# Application uniforme de la police Minecraft 2 
	if custom_font:
		current_turn_label.add_theme_font_override("normal_font", custom_font)
		current_turn_label.add_theme_font_override("bold_font", custom_font) 
		current_turn_label.add_theme_font_size_override("normal_font_size", 17)
	
	current_turn_label.text = current_turn_text
	
	margin_container.add_child(current_turn_label)
	
	# Gestion de l'historique (FIFO)
	if log_list.get_child_count() >= MAX_SUMMARIES:
		log_list.get_child(0).queue_free()
		
	log_list.add_child(margin_container)

# Mise à jour du log en cours de route
func update_turn_log(extra_info: String):
	if current_turn_label:
		current_turn_text += " " + extra_info
		current_turn_label.text = current_turn_text

func _ready() -> void:
	# Test avec police et couleurs uniquement
	start_new_turn_log("test", 11, "PropName")
	update_turn_log("et a [color=green]acheté[/color] la propriété.")
	update_turn_log("[color=orange](Effet de classe activé !)[/color]")
