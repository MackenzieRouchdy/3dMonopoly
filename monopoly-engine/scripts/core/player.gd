# player.gd
class_name Player

var id: int
var username: String
var money: int = Constants.STARTING_MONEY
var position: int = 0
var properties: Array = []
var in_jail: bool = false
var jail_turns: int = 0
var is_bankrupt: bool = false

func _init(p_id: int, p_username: String) -> void:
	id = p_id
	username = p_username

func to_dict() -> Dictionary:
	return {
		"id": id,
		"username": username,
		"money": money,
		"position": position,
		"in_jail": in_jail,
		"is_bankrupt": is_bankrupt
	}
