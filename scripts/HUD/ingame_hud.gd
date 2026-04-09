extends Control

func _ready():
	print("=== HUD READY ===")
	print("Player1 size: ", $LeftPanel/Margin/PlayersContainer/Player1.size)
	print("Player1 position: ", $LeftPanel/Margin/PlayersContainer/Player1.position)
	print("PlayersContainer size: ", $LeftPanel/Margin/PlayersContainer.size)
	print("PlayersContainer position: ", $LeftPanel/Margin/PlayersContainer.position)
	print("Margin size: ", $LeftPanel/Margin.size)
	print("PlayersContainer size: ", $LeftPanel/Margin/PlayersContainer.size)
