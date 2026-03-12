extends Node
class_name CardDeck

class Card extends Resource:
	var description: String
	var action: String 
	var value: int
	
	func _init(p_desc: String = "", p_action: String = "", p_value: int = 0):
		description = p_desc
		action = p_action
		value = p_value
		
	func to_dict() -> Dictionary:
		return {
			"description": description,
			"action": action,
			"value": value
		}

var cards: Array[Card] = []
var deck_type: String # "CHANCE" ou "COMMUNITY"

# Méthodes du Deck 

## Mélange le deck 
func shuffle() -> void:
	cards.shuffle()

## Retire la carte du dessus et la gère selon son type 
func draw() -> Card:
	if cards.is_empty():
		return null
	var drawn_card = cards.pop_front()
	return drawn_card

## Pour ajouter des cartes facilement lors de l'initialisation
func add_card(p_desc: String, p_action: String, p_value: int = 0) -> void:
	var new_card = Card.new(p_desc, p_action, p_value)
	cards.append(new_card)

func to_dict() -> Dictionary:
	var cards_array = []
	for card in cards:
		cards_array.append(card.to_dict())
	
	return {
		"deck_type": deck_type,
		"cards": cards_array,
		"cards_count": cards.size()
	}

func from_dict(data: Dictionary) -> void:
	deck_type = data.get("deck_type", "")
	cards.clear()
	if data.has("cards"):
		for card_data in data["cards"]:
			var new_card = Card.new(
				card_data["description"], 
				card_data["action"], 
				card_data["value"]
			)
			cards.append(new_card)
