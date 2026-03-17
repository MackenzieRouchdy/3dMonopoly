##ui_manager.gd
#extends CanvasLayer
#class_name UIManager
#
#func _ready() -> void:
	#GameManager.game_setup_complete.connect(_on_setup_complete)
	#GameManager.turn_started.connect(_on_turn_started)
	#GameManager.turn_ended.connect(_on_turn_ended)
	#GameManager.player_moved.connect(_on_player_moved)
	#GameManager.player_eliminated.connect(_on_player_eliminated)
	#GameManager.game_ended.connect(_on_game_ended)
	#GameManager.ui_prompt_required.connect(_on_prompt)
#
#func _on_prompt(type: String, data: Dictionary) -> void:
	#match type:
		#"choose_token": _show_token_picker(data)
		#"buy_property": _show_buy_dialog(data)
		#"use_jail_card": _show_jail_options(data)
#
## --- Handlers signaux ---
#func _on_setup_complete() -> void:
	#pass # afficher l'écran de jeu
#
#func _on_turn_started(player: Player) -> void:
	#pass # afficher "c'est le tour de X", activer bouton lancer dés
#
#func _on_turn_ended(player: Player) -> void:
	#pass # désactiver les boutons
#
#func _on_player_moved(player, from_idx, to_idx) -> void:
	#pass # déléguer à SandboxBoard.move_pawn()
#
#func _on_player_eliminated(player: Player) -> void:
	#pass # afficher message élimination
#
#func _on_game_ended(winner: Player) -> void:
	#pass # écran de victoire
#
## --- Dialogs prompt ---
#func _show_token_picker(data: Dictionary) -> void:
	## afficher les pions disponibles
	## quand le joueur choisit :
	#GameManager.player_decision_made.emit("choose_token", {"token": "car"})
#
#func _show_buy_dialog(data: Dictionary) -> void:
	## afficher "Acheter [propriété] pour [prix]$ ?"
	## boutons Oui / Non -> émettre la décision
	#GameManager.player_decision_made.emit("buy_property", {"decision": "buy"})
	## ou
	#GameManager.player_decision_made.emit("buy_property", {"decision": "skip"})
#
#func _show_jail_options(data: Dictionary) -> void:
	## afficher options : utiliser carte / payer 50$ / tenter doubles
	#GameManager.player_decision_made.emit("use_jail_card", {"decision": "use_card"})
