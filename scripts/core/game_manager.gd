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
var current_player_index : int=0#index du joueur courant dans players
var board : Board				#réf au plateau
var bank : Bank					#réf à la banque
var dice : Dice					#réf aux dés
var card_decks: Dictionary		# {"chance":CardDeck, "community":CardDeck}
var game_over: bool				#True quand partie terminée
var time_limit_reached:bool		#Mis à true par un noeud externe
var last_creditor: Player = null#dernier créditeur pour gérer les éliminations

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
	
	for player in all_players: #on def la classe et le token de chaque joueur par signal sur l'ui manager
		ui_prompt_required.emit("choose_token", {"player":player})
		
		var result = await player_decision_made
		player.player_class=result[1]["player_class"]
		player.token=result[1]["token"]
		
	#déterminer l'odre de passage
	var roll_results = {}
	
	#chaque joueur lance les dés
	for player in all_players:
		ui_prompt_required.emit("roll_dice", {"player":player})
		await player_decision_made
		roll_results[player] = dice.roll()
	
	# on trie all_players par ordre décroissant de résultat
	all_players.sort_custom(func(a, b): return roll_results[a] > roll_results[b])
	players = all_players.duplicate()
	game_setup_complete.emit()
	await game_loop()
	
func game_loop() -> void: 
	while not game_over:
		var current_player = players[current_player_index]
		await run_turn(current_player)
		if current_player.is_bankrupt():
			handle_elimination(current_player,last_creditor)
			
		if players.size()==1:
			declare_winner(players[0])
			break
		if time_limit_reached:
			declare_richest_winner()
			break
		if not current_player.is_bankrupt():
			current_player_index=(current_player_index+1)%players.size()
	
	
func run_turn(player : Player) -> void:
	player.doubles_streak=0
	last_creditor=null
	var roll_result=0
	turn_started.emit(player)
	
	#logique prison 
	if player.in_jail:
		ui_prompt_required.emit("roll_dice", {"player":player})
		await player_decision_made	#on lance le signal pour ui roll dice
		roll_result=dice.roll()
		if dice.die1==dice.die2 :	#si on fait un double on sort
			player.in_jail=false
		elif player.jail_turns==3: 	#si on a passé 3 tours en prison  on paye 50 puis on sort 
			player.in_jail=false
			player.pay(Constants.PRISON_ESCAPE_PRICE)
		elif player.get_out_of_jail_cards>=1: #si aucune des autres conditions sont acceptées on peut utiliser une carte sortie de prison
			ui_prompt_required.emit("use_jail_card", {"player":player})
			var decision = await player_decision_made	#on demande au joueur si il veut utiliser sa carte sortie si il en a une
			if decision[1]=="yes":
				player.in_jail=false
		if player.in_jail:	#si aucune des conditions n'est remplie, on reste en prison
			player.jail_turns+=1
			turn_ended.emit(player)
			return
		
	player.jail_turns = 0
	var is_in_doubles = true #var pour enclencher la boucle et la condition
	while is_in_doubles:			#lancé de dés consécutifs si doubles
		
		if roll_result!=0:
			is_in_doubles = false
		else:
			ui_prompt_required.emit("roll_dice", {"player":player})
			await player_decision_made	#on lance le signal pour ui roll dice
			roll_result=dice.roll()	#roll dice
			
			if dice.die1==dice.die2:	#si double
				player.doubles_streak+=1#on augmente la streak
			else:
				is_in_doubles = false	#sinon on sors de la boucle, on relance pas les dés
		if player.doubles_streak ==3:#si 3 doubles d'affilée prison
			player.go_to_jail()
			turn_ended.emit(player)
			return
		else:
			var from_pos = player.position
			var passed_go = player.move(roll_result)
			if passed_go:
				bank.pay_player(player, Constants.GO_BONUS)
			player_moved.emit(player, from_pos, player.position)
			roll_result = 0
			
	var space = board.get_space(player.position)
	
	match space.type:
		Space.Type.GO:
			pass #on gère l'argent du go space plus tot
			
		Space.Type.FREE_PARKING:
			pass
			
		Space.Type.JAIL_VISIT:
			pass

		Space.Type.PROPERTY:
			await _handle_buyable_space(player,space,roll_result)

		Space.Type.RAILROAD:
			await _handle_buyable_space(player,space,roll_result)
		
		Space.Type.UTILITY:
			await _handle_buyable_space(player,space,roll_result)
			
		Space.Type.TAX:
			player.pay(Constants.TAX_PRICE) #taxe simplifiée pour le scope du projet, taxe flat
			
		Space.Type.CHANCE:
			var new_card = card_decks["chance"].draw()
			_apply_card(player,new_card)
			
		Space.Type.COMMUNITY_CHEST:
			var new_card = card_decks["community"].draw()
			_apply_card(player,new_card)
			
		Space.Type.GO_TO_JAIL:
			player.go_to_jail()
			
	turn_ended.emit(player)

func _handle_buyable_space(player: Player ,space: Space ,roll_result : int) ->void :
	if space.owner==null:
		ui_prompt_required.emit("buy_property", {"space": space, "price": space.price})
		var result = await player_decision_made
		if result[1]["decision"] == "buy":
			player.pay(space.price)
			space.owner=player
			player.properties.append(space)
	else :
		if space.owner != player :
			var rent = space.current_rent(board,roll_result)
			player.pay(rent)
			space.owner.receive(rent)
			last_creditor=space.owner


func handle_elimination(player : Player, creditor: Player=null) -> void: #fonction pour gérer l'élimination d'un joueur du jeu
	for space in player.properties:
		for i in space.houses: #on enlève les maisons
			bank.return_house()
		space.houses=0
		if space.has_hotel: #on enlève l'hotel si y'en a un
			bank.return_hotel()
			space.has_hotel=false
		if creditor!=null: #si le joueur à été éliminé par un autre joueur
			space.owner = creditor #on transfère la propriété au joueur qui a éliminé le joueur
			creditor.properties.append(space)
		else:
			space.owner = null
	players.erase(player)
	player_eliminated.emit(player)
	
func declare_winner(player: Player) -> void:
	game_over=true
	game_ended.emit(player)
	
func declare_richest_winner() -> void:
	var winner = players[0]
	for player in players:
		if _total_value(player) > _total_value(winner):
			winner = player
	declare_winner(winner)

func _total_value(player:Player) -> int:
	var total_value = player.money
	for space in player.properties:
		total_value+=space.price
		if space.houses > 0:
			total_value+= space.house_cost*space.houses
		if space.has_hotel:
			total_value+=space.hotel_cost
	return total_value

func _apply_card(player: Player, card: CardDeck.Card) -> void:
	match card.action:
		"collect": 
			player.receive(card.value)
		"pay":
			player.pay(card.value)
		"move_to":
			if player.go_to(card.value):
				bank.pay_player(player, Constants.GO_BONUS)
		"go_to_jail":
			player.go_to_jail()
		"get_out_of_jail":
			player.get_out_of_jail_cards+=1
		
func to_snapshot() -> Dictionary:
	var players_array = []
	for player in all_players:
		players_array.append(player.to_dict())
	
	var board_array = []
	for space in board.spaces:
		if space.owner != null or space.houses > 0 or space.has_hotel:
			board_array.append(space.to_dict())
	
	return {
		"mainID": 4,
		"subID": 1,
		"erreur": false,
		"data": {
			"lobbyID": 0,  # à remplir selon ton implémentation réseau
			"state": {
				"currentPlayerID": players[current_player_index].id,
				"players": players_array,
				"board": board_array
				}
			}
	}
	
func apply_snapshot(data: Dictionary) -> void:
	var state = data["data"]["state"]
	
	# 1. reconstruire les joueurs
	for p in state["players"]:
		var player = Player.new(p["id"], p["player_name"])
		player.from_dict(p)
		all_players.append(player)
		if not player.is_eliminated:
			players.append(player)
	
	# 2. résoudre les propriétés (indices -> objets Space)
	for p_data in state["players"]:
		var player = get_player_by_id(p_data["id"])
		for idx in p_data["properties"]:
			player.properties.append(board.get_space(idx))
	
	# 3. restaurer l'état du plateau
	for s in state["board"]:
		var space = board.get_space(s["index"])
		space.from_dict(s)
	
	# 4. définir le joueur courant
	current_player_index = players.find(get_player_by_id(state["currentPlayerID"]))

func get_player_by_id(id:int) -> Player:
	for player in all_players:
		if id == player.id:
			return player
	return null
