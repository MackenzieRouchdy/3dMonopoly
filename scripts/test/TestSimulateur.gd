extends Node
# TestSimulateur.gd

@export var delai : float = 2.0

func _ready():
	return
	Global.my_client_id = 1
	Global.joueurs = [1, 99, 54 , 55]
	Global.lobby_players = [
		{"clientID": 1, "username": "AAAAAA"},
		{"clientID": 99, "username": "DDDDDD"},
		{"clientID": 54, "username": "BBBBBBB"},
		{"clientID": 55, "username": "CCCCCC"}
	]
	Global.positions_joueurs = {}
	Global.proprietes_joueurs = {}
	
	await get_tree().create_timer(0.5).timeout
	await _simuler_partie()

func _simuler_partie():
	print("=== DEBUT SIMULATION ===")

	# 1. GAME_STARTED
	print("[SIM] GAME_STARTED")
	Reseau.jeu_demarre.emit({
		"matchID": 42,
		"nombre_tour": 10,
		"mapID": 1,
		"moneyStart": 1500,
		"currentClientID": 1
	})
	await get_tree().create_timer(delai).timeout

	# 2. DICE_ROLLED joueur 1
	print("[SIM] DICE_ROLLED joueur 1 (1+2=3)")
	Reseau.des_lances.emit({ "dice1": 1, "dice2": 4, "card": -1 })
	await _attendre_fin_deplacement()

	# 3. END_TURN joueur 1
	print("[SIM] END_TURN joueur 1")
	Reseau.fin_tour.emit(1)
	await get_tree().create_timer(delai).timeout

	# 4. TURN_CHANGED -> joueur 99
	print("[SIM] TURN_CHANGED -> joueur 99")
	Reseau.tour_change.emit(99)
	await get_tree().create_timer(delai).timeout

	# 5. DICE_ROLLED joueur 99
	print("[SIM] DICE_ROLLED joueur 99 (2+5=7)")
	Reseau.des_lances.emit({ "dice1": 2, "dice2": 5, "card": 100 })
	await _attendre_fin_deplacement()

	# 6. END_TURN joueur 99
	print("[SIM] END_TURN joueur 99")
	Reseau.fin_tour.emit(99)
	await get_tree().create_timer(delai).timeout

	await get_tree().create_timer(2.0).timeout
	# 7. TURN_CHANGED -> joueur 1
	print("[SIM] TURN_CHANGED -> joueur 1")
	Reseau.tour_change.emit(1)

	print("=== FIN SIMULATION ===")

func _attendre_fin_deplacement() -> void:
	# On attend que l'animation des dés + le déplacement soient terminés
	# On poll jusqu'à ce que move_pion soit fini en attendant le signal
	# La durée max couvre animation dés (~1.5s) + déplacement (~2s par case)
	await get_tree().create_timer(delai * 3).timeout
