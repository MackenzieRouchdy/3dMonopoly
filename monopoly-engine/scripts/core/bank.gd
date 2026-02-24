#bank.gd
extends Node
class_name Bank

var total_houses: int = Constants.MAX_HOUSES
var total_hotels: int = Constants.MAX_HOTELS

func pay_player(player: Player, amount:int) ->void:
	player.receive(amount)
	
func collect_from_player(player: Player, amount:int)->void:
	player.pay(amount)
	
func transfer(from: Player,to: Player, amount:int)->void:
	from.pay(amount)
	to.receive(amount)
	
func buy_house() -> bool:
	if total_houses > 0:
			total_houses -= 1
			return true
	return false
		
func return_house() -> void:
	total_houses +=1
	total_houses = min(Constants.MAX_HOUSES,total_houses) #failsafe pour être sur qu'on dépasse pas le max
	
func buy_hotel() -> bool:
	if total_hotels > 0:
			total_hotels -= 1
			return true
	return false
		
func return_hotels() -> void:
	total_hotels +=1
	total_hotels = min(Constants.MAX_HOTELS,total_hotels) #failsafe pour être sur qu'on dépasse pas le max
