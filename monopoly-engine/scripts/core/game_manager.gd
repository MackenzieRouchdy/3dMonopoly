extends Node
class_name GameManager

signal game_setup_complete
signal turn_started(player: Player)
signal turn_ended(player: Player)
signal player_moved(player, from_idx, to_idx)
signal player_eliminated(player: Player)
signal game_ended(winner: Player)
signal ui_prompt_required(type: String, data: Dictionary)
signal player_decision_made(decision: String, data: Dictionary)

var players : Array[Player] 	#joueurs actifs
var all_players : Array[Player] #tous les joueurs, même sortis de la partie
var current_player_index : int	#index du joueur courant dans players
var board : Board				#réf au plateau
var bank : Bank					#réf à la banque
var dice : Dice					#réf aux dés
var card_decks: Dictionary		# {"chance":CardDeck, "community":CardDeck}
var game_over: bool				#True quand partie terminée
var time_limit_reached			#Mis à true par un noeud externe

func start_game(player_configs: Array[Dictionary]) ->void : #pour les player config on considère un id et le nom en string, le pion et la classe sont choisis extérieurement
	#init des éléments
	for config in player_configs:
		var player = Player.new(config["id"], config["player_name"])
		all_players.append(player)
		players.append(player)
	
	board = Board.new()
	add_child(board)
	
	bank = Bank.new()
	add_child(bank)
	
	dice = Dice.new()
	add_child(dice)
	
	var chance_deck = CardDeck.new()
	add_child(chance_deck)

	var community_deck = CardDeck.new()
	add_child(community_deck)
	card_decks = {
		"chance": chance_deck,
		"community": community_deck
	}
	#chaque joueur commence de base avec Constants.STARTING_MONEY
	
	#on mélange les decks
	card_decks["chance"].shuffle()
	card_decks["community"].shuffle()
	
	for player in all_players:
		ui_prompt_required.emit("choose_token", {"player":player})
		
		var result = await player_decision_made
		player.player_class=result.class
		player.token=result.token
	
