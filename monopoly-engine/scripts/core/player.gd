# player.gd
extends Resource 
class_name Player

# id et cosmétiques
var id: int
var player_name: String
var token: String 
var player_class: String 

#eco et pos
var money: int = Constants.STARTING_MONEY
var position: int = 0
var properties: Array = []

#Etats spéciaux
var in_jail: bool = false
var jail_turns: int = 0
var is_eliminated: bool = false
var get_out_of_jail_cards: int = 0
var doubles_streak: int = 0

#fonction pour bouger
func move(steps: int) -> bool:
	position = (position + steps) % Constants.TOTAL_SPACES
	return position < steps

func go_to(space: int) -> bool:
	var temp = position
	position = space
	return temp>position

#fonction pour aller en prison
func go_to_jail() -> void:
	position=10
	in_jail=true
	jail_turns=0
	doubles_streak=0

#fonction pour envoyer de l'argent
func pay(amount: int) -> void:
	money-= amount

#fonction pour recevoir de l'argent
func receive(amount: int) -> void:
	money+= amount
	
#fonction pour détecter si le joueur remplis la condition bankrupt
func is_bankrupt() -> bool:
	return money<0

#fonction d'initialisation du player, il faudra certainement ajouter des trucs comme le token et la classe plus tard
func _init(p_id: int, p_username: String) -> void:
	id = p_id
	player_name = p_username

#to dict pour json pour réseau
func to_dict() -> Dictionary:
	return {
		"id": id,
		"player_name": player_name,
		"token": token,
		"player_class": player_class,
		"money": money,
		"position": position,
		"in_jail": in_jail,
		"jail_turns": jail_turns,
		"get_out_of_jail_cards": get_out_of_jail_cards,
		"doubles_streak": doubles_streak,
		"is_eliminated": is_eliminated,
		"properties": properties
	}

#from dict pour récupérer d'une snapshot
func from_dict(data: Dictionary) -> void:
	id = data["id"]
	player_name = data["player_name"]
	token = data["token"]
	player_class = data["player_class"]
	money = data["money"]
	position = data["position"]
	in_jail = data["in_jail"]
	jail_turns = data["jail_turns"]
	get_out_of_jail_cards = data["get_out_of_jail_cards"]
	doubles_streak = data["doubles_streak"]
	is_eliminated = data["is_eliminated"]
	properties = data["properties"]
