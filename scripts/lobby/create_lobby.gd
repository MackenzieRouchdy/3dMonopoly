extends Control

func _ready():
	Reseau.lobby_cree.connect(_on_lobby_create)
	
var request_data = {
		"mainID": 1,
		"subID": 1,
		"data": {
			"username": username,
			"password": password
		}
	}
	
func _on_lobby_create():
	print("Mon ID : ", Global.my_client_id)
	
