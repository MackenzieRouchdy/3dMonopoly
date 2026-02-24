#space.gd
extends Resource
class_name space

#enum des types de cases
enum Type {
	GO,              # Case Départ
	PROPERTY,        # Case couleur (maisons/hôtels)
	RAILROAD,        # Gare
	UTILITY,         # Service public (Électricité/Eaux)
	TAX,             # Taxe
	CHANCE,          # Carte Chance
	COMMUNITY_CHEST, # Carte Caisse de communauté
	GO_TO_JAIL,      # Case "Allez en prison"
	FREE_PARKING,    # Parc Gratuit
	JAIL_VISIT       # Simple visite de la prison
}

@export var index:int               #0 à 39
@export var space_name: String      #nom affiché
@export var type: Type              #type choisi dans l'enum
@export var color_group: String     

@export var price: int = 0
@export var rent: Array[int] =[]
@export var house_cost: int = 0
@export var hotel_cost: int = 0

var owner: Player = null
var houses: int = 0
var has_hotel: bool = false

func is_owned() ->bool:
    return owner!= null

func owner_has_monopoly(board: Node) -> bool:
    var group_spaces = board.get_spaces_by_group(color_group)
    for s in group_spaces:
        if s.owner != owner:
            return false
    return true

func current_rent(board: Node, last_dice_total: int = 0) -> int:
    if not is_owned():
        return 0

    match type:
        Type.RAILROAD
            var count = 0
            for s in board.spaces:
                if s.type == Type.RAILROAD and s.owner == owner:
                    count+=1
            return 25 * pow(2, count-1)

        Type.UTILITY
            var count = 0
            for s in board.spaces:
                if s.type == Type.UTILITY and s.owner == owner:
                    count+=1
            var multiplier = 4 if count ==1 else 10
            return last_dice_total * multiplier

        Type.PROPERTY
            if has_hotel:
                return rent[5]
            if houses > 0:
                return rent[houses]
            
            if owner_has_monopoly(board):
                return rent[0]*2
            return rent[0]

func to_dict() -> Dictionary:
	return {
		"index": index,
		"owner_id": owner.id if owner else -1, # -1 si banque [cite: 167]
		"houses": houses,
		"has_hotel": has_hotel
	} 

func from_dict(data: Dictionary) -> void:
    houses = data["houses"]
    has_hotel = data["has_hotel"]

    var owner_id = data["owner_id"]
    if owner_id == -1:
        owner = null
    else:
        owner = GameManager.get_player_by_id(owner_id)