# game_controller.gd
class_name GameController

var players: Array[Player] = []
var current_player_index: int = 0
var turn_number: int = 0

func get_current_player() -> Player:
	return players[current_player_index]

func next_turn() -> void:
	current_player_index = (current_player_index + 1) % players.size()
	turn_number += 1

func apply_server_state(state: Dictionary) -> void:
	# Reçoit l'état du serveur et met à jour localement
	# À compléter quand le protocole réseau est défini
	pass
