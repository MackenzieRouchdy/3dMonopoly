extends Control


@onready var player1_name = $LeftPanel/Margin/PlayersContainer/Player1/MarginContainer/ElementsPlayer/VBoxContainer/P1_Name
@onready var player2_name = $LeftPanel/Margin/PlayersContainer/Player2/MarginContainer/ElementsPlayer/VBoxContainer/P2_Name
@onready var player3_name = $LeftPanel/Margin/PlayersContainer/Player3/MarginContainer/ElementsPlayer/VBoxContainer/P3_Name
@onready var player4_name = $LeftPanel/Margin/PlayersContainer/Player4/MarginContainer/ElementsPlayer/VBoxContainer/P4_Name

var _slot_labels : Array

func _ready() -> void:
	_slot_labels = [player1_name, player2_name, player3_name, player4_name]
	for i in Global.lobby_players.size():
		_slot_labels[i].text = Global.lobby_players[i]["username"]
	#_test_pseudos()

#func _test_pseudos() -> void:
	#Global.lobby_players = [
		#{ "clientID": 1, "username": "AAAAA" },
		#{ "clientID": 2, "username": "BBBBBB" },
		#{ "clientID": 3, "username": "CCCCCC" },
		#{ "clientID": 4, "username": "DDDDDd" },
	#]
	#for i in Global.lobby_players.size():
		#_slot_labels[i].text = Global.lobby_players[i]["username"]
